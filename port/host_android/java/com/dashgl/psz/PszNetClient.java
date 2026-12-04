package com.dashgl.psz;

import android.util.Base64;
import android.util.Log;

import org.json.JSONArray;
import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.EOFException;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetSocketAddress;
import java.net.Socket;
import java.net.URI;
import java.nio.charset.StandardCharsets;
import java.security.SecureRandom;
import java.util.ArrayDeque;

import javax.net.ssl.SSLSocket;
import javax.net.ssl.SSLSocketFactory;

/**
 * Pure-Android RFC 6455 WebSocket relay client for Phantasy Star Zero Multi-Play.
 * Connects to wss://psz-relay.kion-87a.workers.dev (cross-platform with PS Vita, macOS, Linux, Windows, Web).
 */
public final class PszNetClient {
    private static final String TAG = "PSZ-Net";
    private static final String DEFAULT_SERVER = "wss://psz-relay.kion-87a.workers.dev";
    private static final int EV_ROOMS        = 1;
    private static final int EV_HOSTED       = 2;
    private static final int EV_JOINED       = 3;
    private static final int EV_PEER_JOIN    = 4;
    private static final int EV_PEER_LEAVE   = 5;
    private static final int EV_DATA         = 6;
    private static final int EV_DISCONNECTED = 7;

    private static final Object LOCK = new Object();
    private static final Object WRITE_LOCK = new Object();
    private static final ArrayDeque<byte[]> EV_QUEUE = new ArrayDeque<>();
    private static final ArrayDeque<byte[]> TX_QUEUE = new ArrayDeque<>();
    private static final SecureRandom RNG = new SecureRandom();

    private static String serverBase = DEFAULT_SERVER;
    private static Socket sock = null;
    private static OutputStream outStream = null;
    private static boolean txWorkerStarted = false;
    private static long genCounter = 0;
    private static int role = 0; // 0=idle, 1=scan, 2=host, 3=client
    private static byte[] hostBeacon = new byte[80];
    private static int hostBeaconLen = 0;
    private static final String[] roomIds = new String[4];
    private static int roomCount = 0;

    private PszNetClient() {}

    private static void pushEvLocked(byte[] ev) {
        if (EV_QUEUE.size() >= 128) EV_QUEUE.removeFirst();
        EV_QUEUE.addLast(ev);
    }

    private static void closeSocketQuiet(Socket s) {
        if (s != null) {
            try { s.close(); } catch (Throwable ignored) {}
        }
    }

    private static void ensureTxWorkerLocked() {
        if (txWorkerStarted) return;
        txWorkerStarted = true;
        Thread tx = new Thread(() -> {
            while (true) {
                byte[] pkt;
                OutputStream os;
                synchronized (TX_QUEUE) {
                    while (TX_QUEUE.isEmpty()) {
                        try { TX_QUEUE.wait(); } catch (InterruptedException ignored) {}
                    }
                    pkt = TX_QUEUE.pollFirst();
                }
                if (pkt == null || pkt.length < 2) continue;
                int opcode = pkt[0] & 0x0f;
                byte[] payload = new byte[pkt.length - 1];
                System.arraycopy(pkt, 1, payload, 0, payload.length);
                synchronized (LOCK) {
                    os = outStream;
                }
                if (os != null) {
                    sendFrameSync(os, opcode, payload);
                }
            }
        }, "PSZ-NetTx");
        tx.setDaemon(true);
        tx.start();
    }

    private static void enqueueFrame(int opcode, byte[] payload) {
        byte[] item = new byte[1 + payload.length];
        item[0] = (byte) (opcode & 0x0f);
        System.arraycopy(payload, 0, item, 1, payload.length);
        synchronized (TX_QUEUE) {
            if (TX_QUEUE.size() >= 64) TX_QUEUE.removeFirst();
            TX_QUEUE.addLast(item);
            TX_QUEUE.notifyAll();
        }
    }

    public static void disconnect() {
        Socket toClose;
        synchronized (LOCK) {
            genCounter++;
            role = 0;
            toClose = sock;
            sock = null;
            outStream = null;
            EV_QUEUE.clear();
        }
        synchronized (TX_QUEUE) {
            TX_QUEUE.clear();
        }
        closeSocketQuiet(toClose);
    }

    public static int host(byte[] beacon) {
        synchronized (LOCK) {
            hostBeacon = new byte[80];
            if (beacon != null && beacon.length > 0) {
                hostBeaconLen = Math.min(80, beacon.length);
                System.arraycopy(beacon, 0, hostBeacon, 0, hostBeaconLen);
            } else {
                hostBeaconLen = 80;
            }
        }
        return connectPath("/ws/host", 2);
    }

    public static int scan() {
        return connectPath("/ws/scan", 1);
    }

    public static int join(int roomIdx) {
        String rid;
        synchronized (LOCK) {
            if (roomIdx < 0 || roomIdx >= roomCount || roomIds[roomIdx] == null || roomIds[roomIdx].isEmpty()) {
                return -1;
            }
            rid = roomIds[roomIdx];
        }
        return connectPath("/ws/join/" + rid, 3);
    }

    public static void setEntry(int allow) {
        synchronized (LOCK) {
            if (role != 2 || outStream == null) return;
            ensureTxWorkerLocked();
        }
        String msg = allow != 0 ? "{\"t\":\"entry\",\"allow\":true}" : "{\"t\":\"entry\",\"allow\":false}";
        Log.i(TAG, "setEntry allow=" + (allow != 0));
        enqueueFrame(0x1, msg.getBytes(StandardCharsets.UTF_8));
    }

    public static int sendBinary(byte[] data) {
        if (data == null || data.length == 0 || data.length > 1020) return -1;
        synchronized (LOCK) {
            if (outStream == null) return -1;
            ensureTxWorkerLocked();
        }
        // Strictly non-blocking so the 30/60 FPS render thread NEVER stalls on TLS/Wi-Fi I/O!
        enqueueFrame(0x2, data);
        return data.length;
    }

    public static byte[] pollEvent() {
        synchronized (LOCK) {
            return EV_QUEUE.pollFirst();
        }
    }

    private static boolean sendFrameSync(OutputStream os, int opcode, byte[] payload) {
        if (os == null) return false;
        int len = payload.length;
        if (len > 65535) return false;
        byte[] mask = new byte[4];
        RNG.nextBytes(mask);
        int hlen = (len < 126) ? 6 : 8;
        byte[] frame = new byte[hlen + len];
        frame[0] = (byte) (0x80 | (opcode & 0x0f));
        if (len < 126) {
            frame[1] = (byte) (0x80 | len);
            System.arraycopy(mask, 0, frame, 2, 4);
        } else {
            frame[1] = (byte) (0x80 | 126);
            frame[2] = (byte) ((len >> 8) & 0xff);
            frame[3] = (byte) (len & 0xff);
            System.arraycopy(mask, 0, frame, 4, 4);
        }
        for (int i = 0; i < len; i++) {
            frame[hlen + i] = (byte) (payload[i] ^ mask[i & 3]);
        }
        synchronized (WRITE_LOCK) {
            try {
                os.write(frame);
                os.flush();
                return true;
            } catch (IOException e) {
                return false;
            }
        }
    }

    private static void readExact(InputStream in, byte[] buf, int off, int len) throws IOException {
        int got = 0;
        while (got < len) {
            int n = in.read(buf, off + got, len - got);
            if (n < 0) throw new EOFException("EOF");
            got += n;
        }
    }

    private static int connectPath(final String pathSuffix, final int newRole) {
        Socket oldSock;
        final long myGen;
        final String base;
        synchronized (LOCK) {
            genCounter++;
            myGen = genCounter;
            oldSock = sock;
            sock = null;
            outStream = null;
            role = newRole;
            EV_QUEUE.clear();
            base = serverBase;
        }
        closeSocketQuiet(oldSock);

        Thread t = new Thread(() -> runWorker(myGen, base, pathSuffix, newRole), "PSZ-NetWs");
        t.setDaemon(true);
        t.start();
        return 0;
    }

    private static void runWorker(long myGen, String base, String pathSuffix, int myRole) {
        Socket s = null;
        try {
            String trimmed = base;
            while (trimmed.endsWith("/")) trimmed = trimmed.substring(0, trimmed.length() - 1);
            URI uri = URI.create(trimmed + pathSuffix);
            boolean useTls = "wss".equalsIgnoreCase(uri.getScheme()) || "https".equalsIgnoreCase(uri.getScheme());
            String host = uri.getHost();
            int port = uri.getPort();
            if (port <= 0) port = useTls ? 443 : 80;
            String reqPath = uri.getRawPath();
            if (reqPath == null || reqPath.isEmpty()) reqPath = "/";
            if (uri.getRawQuery() != null && !uri.getRawQuery().isEmpty()) {
                reqPath += "?" + uri.getRawQuery();
            }

            Log.i(TAG, "Connecting -> " + trimmed + pathSuffix);
            if (useTls) {
                Socket raw = new Socket();
                raw.connect(new InetSocketAddress(host, port), 10000);
                raw.setTcpNoDelay(true);
                SSLSocketFactory sf = (SSLSocketFactory) SSLSocketFactory.getDefault();
                // IMPORTANT: Pass host to createSocket(raw, host, port, true) so Android Conscrypt sends TLS SNI!
                SSLSocket ss = (SSLSocket) sf.createSocket(raw, host, port, true);
                ss.setTcpNoDelay(true);
                ss.startHandshake();
                s = ss;
            } else {
                s = new Socket();
                s.connect(new InetSocketAddress(host, port), 10000);
                s.setTcpNoDelay(true);
            }

            InputStream in = s.getInputStream();
            OutputStream out = s.getOutputStream();

            byte[] keyRaw = new byte[16];
            RNG.nextBytes(keyRaw);
            String wsKey = Base64.encodeToString(keyRaw, Base64.NO_WRAP);
            String hostHdr = ((useTls && port == 443) || (!useTls && port == 80)) ? host : (host + ":" + port);
            String req = "GET " + reqPath + " HTTP/1.1\r\n"
                    + "Host: " + hostHdr + "\r\n"
                    + "Upgrade: websocket\r\n"
                    + "Connection: Upgrade\r\n"
                    + "Sec-WebSocket-Key: " + wsKey + "\r\n"
                    + "Sec-WebSocket-Version: 13\r\n\r\n";
            out.write(req.getBytes(StandardCharsets.US_ASCII));
            out.flush();

            // Read HTTP 101 response headers
            ByteArrayOutputStream hdrBuf = new ByteArrayOutputStream(512);
            int state = 0;
            while (hdrBuf.size() < 4096) {
                int b = in.read();
                if (b < 0) throw new EOFException("EOF in WS handshake");
                hdrBuf.write(b);
                if ((state == 0 && b == '\r') || (state == 1 && b == '\n')
                        || (state == 2 && b == '\r') || (state == 3 && b == '\n')) {
                    state++;
                    if (state == 4) break;
                } else {
                    state = (b == '\r') ? 1 : 0;
                }
            }
            String resp = hdrBuf.toString("US-ASCII");
            if (!resp.contains(" 101 ")) {
                throw new IOException("WS upgrade failed: " + resp.split("\r\n")[0]);
            }

            synchronized (LOCK) {
                if (myGen != genCounter) {
                    closeSocketQuiet(s);
                    return;
                }
                sock = s;
                outStream = out;
            }
            Log.i(TAG, "Connected (" + pathSuffix + ")");

            // RFC 6455 frame read loop
            byte[] h2 = new byte[2];
            byte[] ext = new byte[8];
            byte[] maskKey = new byte[4];
            while (true) {
                readExact(in, h2, 0, 2);
                int opcode = h2[0] & 0x0f;
                boolean masked = (h2[1] & 0x80) != 0;
                long plen = h2[1] & 0x7f;
                if (plen == 126) {
                    readExact(in, ext, 0, 2);
                    plen = ((ext[0] & 0xff) << 8) | (ext[1] & 0xff);
                } else if (plen == 127) {
                    readExact(in, ext, 0, 8);
                    plen = 0;
                    for (int i = 0; i < 8; i++) plen = (plen << 8) | (ext[i] & 0xffL);
                }
                if (masked) readExact(in, maskKey, 0, 4);
                if (plen > 65536) throw new IOException("WS frame too large: " + plen);
                byte[] payload = new byte[(int) plen];
                if (plen > 0) readExact(in, payload, 0, (int) plen);
                if (masked) {
                    for (int i = 0; i < payload.length; i++) payload[i] ^= maskKey[i & 3];
                }

                if (opcode == 0x1) {
                    handleText(myGen, out, new String(payload, StandardCharsets.UTF_8));
                } else if (opcode == 0x2) {
                    if (payload.length >= 2 && payload.length <= 1020) {
                        int dlen = payload.length - 1;
                        byte[] ev = new byte[4 + dlen];
                        ev[0] = (byte) EV_DATA;
                        ev[1] = payload[0];
                        ev[2] = (byte) (dlen & 0xff);
                        ev[3] = (byte) ((dlen >> 8) & 0xff);
                        System.arraycopy(payload, 1, ev, 4, dlen);
                        synchronized (LOCK) {
                            if (myGen == genCounter) pushEvLocked(ev);
                        }
                    }
                } else if (opcode == 0x8) {
                    break;
                } else if (opcode == 0x9) {
                    sendFrameSync(out, 0xA, payload);
                }
            }
        } catch (Throwable e) {
            Log.i(TAG, "WS loop ended (" + pathSuffix + "): " + e.getMessage());
        } finally {
            closeSocketQuiet(s);
            synchronized (LOCK) {
                if (myGen == genCounter) {
                    boolean notify = (role != 0);
                    sock = null;
                    outStream = null;
                    role = 0;
                    if (notify) {
                        pushEvLocked(new byte[]{(byte) EV_DISCONNECTED, 2});
                    }
                }
            }
        }
    }

    private static void handleText(long myGen, OutputStream out, String jsonStr) {
        try {
            JSONObject m = new JSONObject(jsonStr);
            String t = m.optString("t", "");
            byte[] sendBeaconPayload = null;

            synchronized (LOCK) {
                if (myGen != genCounter) return;
                if ("rooms".equals(t)) {
                    JSONArray rooms = m.optJSONArray("rooms");
                    int cnt = 0;
                    byte[] tmp = new byte[2 + 4 * 80];
                    tmp[0] = (byte) EV_ROOMS;
                    if (rooms != null) {
                        for (int i = 0; i < rooms.length() && cnt < 4; i++) {
                            JSONObject r = rooms.optJSONObject(i);
                            if (r == null) continue;
                            String rid = r.optString("id", "");
                            String b64 = r.optString("beacon", "");
                            if (rid.isEmpty() || b64.isEmpty()) continue;
                            byte[] bd = Base64.decode(b64, Base64.DEFAULT);
                            if (bd == null || bd.length == 0) continue;
                            roomIds[cnt] = rid;
                            int cp = Math.min(80, bd.length);
                            System.arraycopy(bd, 0, tmp, 2 + cnt * 80, cp);
                            cnt++;
                        }
                    }
                    roomCount = cnt;
                    tmp[1] = (byte) cnt;
                    byte[] ev = new byte[2 + cnt * 80];
                    System.arraycopy(tmp, 0, ev, 0, ev.length);
                    pushEvLocked(ev);
                    Log.i(TAG, "rooms update: count=" + cnt);
                } else if ("hosted".equals(t)) {
                    pushEvLocked(new byte[]{(byte) EV_HOSTED, 0});
                    Log.i(TAG, "hosted room=" + m.optString("room", "?"));
                    if (hostBeaconLen > 0) {
                        String b64 = Base64.encodeToString(hostBeacon, 0, hostBeaconLen, Base64.NO_WRAP);
                        String msg = "{\"t\":\"beacon\",\"beacon\":\"" + b64 + "\"}";
                        sendBeaconPayload = msg.getBytes(StandardCharsets.UTF_8);
                    }
                } else if ("joined".equals(t)) {
                    int slot = m.optInt("slot", 1);
                    pushEvLocked(new byte[]{(byte) EV_JOINED, (byte) (slot & 0xff)});
                    Log.i(TAG, "joined slot=" + slot);
                } else if ("peer_join".equals(t)) {
                    int slot = m.optInt("slot", 1);
                    pushEvLocked(new byte[]{(byte) EV_PEER_JOIN, (byte) (slot & 0xff)});
                    Log.i(TAG, "peer_join slot=" + slot);
                } else if ("peer_leave".equals(t)) {
                    int slot = m.optInt("slot", 1);
                    pushEvLocked(new byte[]{(byte) EV_PEER_LEAVE, (byte) (slot & 0xff)});
                    Log.i(TAG, "peer_leave slot=" + slot);
                } else if ("host_left".equals(t) || "error".equals(t)) {
                    pushEvLocked(new byte[]{(byte) EV_DISCONNECTED, 1});
                    Log.w(TAG, "relay event=" + t + " msg=" + jsonStr);
                }
            }
            if (sendBeaconPayload != null) {
                sendFrameSync(out, 0x1, sendBeaconPayload);
            }
        } catch (Throwable ignored) {
        }
    }
}
