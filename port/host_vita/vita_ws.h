/* Native PS Vita SceNet RFC 6455 WebSocket relay client for Phantasy Star Zero.
 *
 * Connects over plain TCP port 80 (ws://psz-relay.kion-87a.workers.dev) into the
 * exact same Cloudflare Workers Durable Object lobby used by Android, macOS,
 * Linux, Windows, and Web builds — enabling seamless cross-platform co-op with
 * zero TLS library overhead on PS Vita's 444 MHz Cortex-A9.
 */
#ifndef PSZ_VITA_WS_H
#define PSZ_VITA_WS_H

#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/net/net.h>
#include <psp2/net/netctl.h>
#include <psp2/sysmodule.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VITA_WS_HOST      "psz-relay.kion-87a.workers.dev"
#define VITA_WS_PORT      80
#define VITA_WS_Q_CAP     64
#define VITA_WS_EV_MAX    1040

#define VITA_WS_EV_ROOMS        1
#define VITA_WS_EV_HOSTED       2
#define VITA_WS_EV_JOINED       3
#define VITA_WS_EV_PEER_JOIN    4
#define VITA_WS_EV_PEER_LEAVE   5
#define VITA_WS_EV_DATA         6
#define VITA_WS_EV_DISCONNECTED 7

typedef struct {
    uint32_t len;
    uint8_t  data[VITA_WS_EV_MAX];
} VitaWsEvent;

static uint8_t              g_vws_net_mem[256 * 1024];
static int                  g_vws_net_inited = 0;
static SceKernelLwMutexWork g_vws_mtx;
static SceKernelLwMutexWork g_vws_tx_mtx;
static int                  g_vws_mtx_inited = 0;

static VitaWsEvent          g_vws_q[VITA_WS_Q_CAP];
static int                  g_vws_q_head = 0, g_vws_q_tail = 0, g_vws_q_cnt = 0;
static volatile int         g_vws_fd = -1;
static volatile int         g_vws_stop = 0;
static volatile uint32_t    g_vws_gen = 0;
static volatile int         g_vws_role = 0; /* 0=idle, 1=scan, 2=host, 3=client */
static SceUID               g_vws_thr = -1;
static char                 g_vws_path[128];
static uint8_t              g_vws_host_beacon[80];
static uint32_t             g_vws_host_beacon_len = 0;
static char                 g_vws_room_ids[4][64];
static int                  g_vws_room_count = 0;
static uint32_t             g_vws_rng = 0x5a17b391u;

static inline uint32_t vws_rand32(void) {
    uint32_t x = g_vws_rng ^ (uint32_t)sceKernelGetProcessTimeLow();
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_vws_rng = x ? x : 0x9e3779b9u;
    return g_vws_rng;
}

#ifndef PSZ_VWS_LOG
#define PSZ_VWS_LOG(msg) do { (void)(msg); } while (0)
#endif

static void vws_logf(const char *fmt, ...) {
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    PSZ_VWS_LOG(buf);
}

static void vws_ensure_init(void) {
    if (!g_vws_mtx_inited) {
        sceKernelCreateLwMutex(&g_vws_mtx, "psz_ws_m", 0, 0, NULL);
        sceKernelCreateLwMutex(&g_vws_tx_mtx, "psz_ws_tx", 0, 0, NULL);
        g_vws_mtx_inited = 1;
    }
    if (!g_vws_net_inited) {
        if (sceSysmoduleIsLoaded(SCE_SYSMODULE_NET) != SCE_SYSMODULE_LOADED) {
            int lrc = sceSysmoduleLoadModule(SCE_SYSMODULE_NET);
            vws_logf("[vita/ws] load SCE_SYSMODULE_NET rc=0x%08x\n", (unsigned)lrc);
        }
        int nst = sceNetShowNetstat();
        if (nst == (int)SCE_NET_ERROR_ENOTINIT) {
            SceNetInitParam param;
            param.memory = g_vws_net_mem;
            param.size   = sizeof(g_vws_net_mem);
            param.flags  = 0;
            int irc = sceNetInit(&param);
            vws_logf("[vita/ws] sceNetInit rc=0x%08x\n", (unsigned)irc);
        }
        int crc = sceNetCtlInit();
        vws_logf("[vita/ws] sceNetCtlInit rc=0x%08x\n", (unsigned)crc);
        g_vws_net_inited = 1;
    }
}

static void vws_q_push_locked(const uint8_t *buf, uint32_t len) {
    if (len == 0 || len > VITA_WS_EV_MAX) return;
    if (g_vws_q_cnt >= VITA_WS_Q_CAP) {
        g_vws_q_head = (g_vws_q_head + 1) % VITA_WS_Q_CAP;
        g_vws_q_cnt--;
    }
    g_vws_q[g_vws_q_tail].len = len;
    memcpy(g_vws_q[g_vws_q_tail].data, buf, len);
    g_vws_q_tail = (g_vws_q_tail + 1) % VITA_WS_Q_CAP;
    g_vws_q_cnt++;
}

static void vws_b64_encode(const uint8_t *in, int len, char *out) {
    static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int o = 0;
    for (int i = 0; i < len; i += 3) {
        int rem = len - i;
        uint32_t v = ((uint32_t)in[i] << 16)
                   | (rem > 1 ? ((uint32_t)in[i + 1] << 8) : 0u)
                   | (rem > 2 ? (uint32_t)in[i + 2] : 0u);
        out[o++] = T[(v >> 18) & 63];
        out[o++] = T[(v >> 12) & 63];
        out[o++] = (rem > 1) ? T[(v >> 6) & 63] : '=';
        out[o++] = (rem > 2) ? T[v & 63] : '=';
    }
    out[o] = '\0';
}

static int vws_b64_decode(const char *src, uint8_t *dst, int cap) {
    static const int8_t T[256] = {
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,
        52,53,54,55,56,57,58,59,60,61,-1,-1,-1, 0,-1,-1,
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,
        15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
        -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
        41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1
    };
    int out = 0, val = 0, bits = -8;
    for (; *src; src++) {
        uint8_t c = (uint8_t)*src;
        if (c == '=') break;
        int d = T[c];
        if (d < 0) continue;
        val = (val << 6) | d;
        bits += 6;
        if (bits >= 0) {
            if (out < cap) dst[out++] = (uint8_t)((val >> bits) & 0xff);
            bits -= 8;
        }
    }
    return out;
}

static int vws_write_all(int fd, const uint8_t *buf, size_t n) {
    size_t sent = 0;
    while (sent < n) {
        int r = sceNetSend(fd, buf + sent, (unsigned int)(n - sent), 0);
        if (r > 0) {
            sent += (size_t)r;
        } else if (r == (int)SCE_NET_ERROR_EAGAIN || r == (int)SCE_NET_ERROR_EINTR ||
                   r == (int)SCE_NET_ERROR_ETIMEDOUT) {
            continue;
        } else {
            vws_logf("[vita/ws] send error r=0x%08x sent=%u/%u\n", (unsigned)r, (unsigned)sent, (unsigned)n);
            return -1;
        }
    }
    return 0;
}

static int vws_read_exact(int fd, uint8_t *buf, size_t n) {
    size_t got = 0;
    while (got < n && !g_vws_stop) {
        int r = sceNetRecv(fd, buf + got, (unsigned int)(n - got), 0);
        if (r > 0) {
            got += (size_t)r;
        } else if (r == 0) {
            vws_logf("[vita/ws] recv EOF\n");
            return -1;
        } else {
            /* On PS Vita libSceNet, sceNetRecv returns SCE_NET_ERROR_* (0x804101xx) directly! */
            if (r == (int)SCE_NET_ERROR_ETIMEDOUT || r == (int)SCE_NET_ERROR_EAGAIN ||
                r == (int)SCE_NET_ERROR_EWOULDBLOCK || r == (int)SCE_NET_ERROR_EINTR) {
                continue;
            }
            int err = *sceNetErrnoLoc();
            if (err == SCE_NET_ETIMEDOUT || err == SCE_NET_EAGAIN || err == SCE_NET_EINTR) {
                continue;
            }
            vws_logf("[vita/ws] recv error r=0x%08x errno=%d\n", (unsigned)r, err);
            return -1;
        }
    }
    return (got == n) ? 0 : -1;
}

static int vws_send_frame(int fd, uint8_t opcode, const uint8_t *payload, size_t len) {
    if (fd < 0 || len > 65535) return -1;
    uint8_t frame[8 + 1056];
    if (len > 1056) return -1;
    size_t hlen = 0;
    frame[hlen++] = (uint8_t)(0x80u | (opcode & 0x0fu));
    if (len < 126) {
        frame[hlen++] = (uint8_t)(0x80u | len);
    } else {
        frame[hlen++] = (uint8_t)(0x80u | 126u);
        frame[hlen++] = (uint8_t)(len >> 8);
        frame[hlen++] = (uint8_t)(len & 0xffu);
    }
    uint32_t mk = vws_rand32();
    uint8_t mask[4] = {
        (uint8_t)(mk & 0xffu), (uint8_t)((mk >> 8) & 0xffu),
        (uint8_t)((mk >> 16) & 0xffu), (uint8_t)((mk >> 24) & 0xffu)
    };
    memcpy(frame + hlen, mask, 4);
    hlen += 4;
    for (size_t i = 0; i < len; i++) frame[hlen + i] = payload[i] ^ mask[i & 3u];

    sceKernelLockLwMutex(&g_vws_tx_mtx, 1, NULL);
    int rc = vws_write_all(fd, frame, hlen + len);
    sceKernelUnlockLwMutex(&g_vws_tx_mtx, 1);
    return rc;
}

/* Minimal flat JSON helpers for psz-relay messages */
static int vws_json_find_str(const char *start, const char *end, const char *key, char *out, size_t cap) {
    char pat[48];
    snprintf(pat, sizeof(pat), "\"%s\"", key);
    size_t plen = strlen(pat);
    for (const char *p = start; p + plen < end; p++) {
        if (memcmp(p, pat, plen) == 0) {
            const char *q = p + plen;
            while (q < end && (*q == ' ' || *q == '\t' || *q == ':')) q++;
            if (q >= end || *q != '"') continue;
            q++;
            size_t o = 0;
            while (q < end && *q != '"') {
                if (*q == '\\' && q + 1 < end) q++;
                if (o + 1 < cap) out[o++] = *q;
                q++;
            }
            out[o] = '\0';
            return 1;
        }
    }
    return 0;
}

static int vws_json_find_int(const char *start, const char *end, const char *key, int def_val) {
    char pat[48];
    snprintf(pat, sizeof(pat), "\"%s\"", key);
    size_t plen = strlen(pat);
    for (const char *p = start; p + plen < end; p++) {
        if (memcmp(p, pat, plen) == 0) {
            const char *q = p + plen;
            while (q < end && (*q == ' ' || *q == '\t' || *q == ':')) q++;
            if (q < end && (*q == '-' || (*q >= '0' && *q <= '9'))) {
                return atoi(q);
            }
        }
    }
    return def_val;
}

static void vws_handle_text(uint32_t my_gen, int fd, const char *json, size_t jlen) {
    const char *end = json + jlen;
    char t[32];
    if (!vws_json_find_str(json, end, "t", t, sizeof(t))) return;

    char send_beacon_msg[256];
    send_beacon_msg[0] = '\0';

    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    if (my_gen != g_vws_gen) {
        sceKernelUnlockLwMutex(&g_vws_mtx, 1);
        return;
    }

    if (strcmp(t, "rooms") == 0) {
        uint8_t ev[2 + 4 * 80];
        memset(ev, 0, sizeof(ev));
        ev[0] = VITA_WS_EV_ROOMS;
        int cnt = 0;
        const char *arr = strstr(json, "\"rooms\":[");
        if (!arr) arr = strstr(json, "\"rooms\"");
        if (arr) {
            const char *lb = strchr(arr, '[');
            if (lb && lb < end) {
                const char *p = lb + 1;
                while (p < end && *p != ']' && cnt < 4) {
                    const char *ob = strchr(p, '{');
                    if (!ob || ob >= end) break;
                    const char *cb = strchr(ob, '}');
                    if (!cb || cb >= end) break;
                    char rid[64], b64[160];
                    if (vws_json_find_str(ob, cb, "id", rid, sizeof(rid)) &&
                        vws_json_find_str(ob, cb, "beacon", b64, sizeof(b64)) &&
                        rid[0] && b64[0]) {
                        uint8_t raw[80];
                        memset(raw, 0, sizeof(raw));
                        int n = vws_b64_decode(b64, raw, 80);
                        if (n > 0) {
                            snprintf(g_vws_room_ids[cnt], sizeof(g_vws_room_ids[cnt]), "%s", rid);
                            memcpy(ev + 2 + cnt * 80, raw, 80);
                            cnt++;
                        }
                    }
                    p = cb + 1;
                }
            }
        }
        g_vws_room_count = cnt;
        ev[1] = (uint8_t)cnt;
        vws_q_push_locked(ev, (uint32_t)(2 + cnt * 80));
        vws_logf("[vita/ws] rooms update count=%d\n", cnt);
    } else if (strcmp(t, "hosted") == 0) {
        uint8_t ev[2] = { VITA_WS_EV_HOSTED, 0 };
        vws_q_push_locked(ev, 2);
        vws_logf("[vita/ws] room hosted (sending %uB beacon)\n", g_vws_host_beacon_len);
        if (g_vws_host_beacon_len > 0) {
            char b64[128];
            vws_b64_encode(g_vws_host_beacon, (int)g_vws_host_beacon_len, b64);
            snprintf(send_beacon_msg, sizeof(send_beacon_msg),
                     "{\"t\":\"beacon\",\"beacon\":\"%s\"}", b64);
        }
    } else if (strcmp(t, "joined") == 0) {
        int slot = vws_json_find_int(json, end, "slot", 1);
        uint8_t ev[2] = { VITA_WS_EV_JOINED, (uint8_t)(slot & 0xff) };
        vws_q_push_locked(ev, 2);
        vws_logf("[vita/ws] joined slot=%d\n", slot);
    } else if (strcmp(t, "peer_join") == 0) {
        int slot = vws_json_find_int(json, end, "slot", 1);
        uint8_t ev[2] = { VITA_WS_EV_PEER_JOIN, (uint8_t)(slot & 0xff) };
        vws_q_push_locked(ev, 2);
        vws_logf("[vita/ws] peer_join slot=%d\n", slot);
    } else if (strcmp(t, "peer_leave") == 0) {
        int slot = vws_json_find_int(json, end, "slot", 1);
        uint8_t ev[2] = { VITA_WS_EV_PEER_LEAVE, (uint8_t)(slot & 0xff) };
        vws_q_push_locked(ev, 2);
        vws_logf("[vita/ws] peer_leave slot=%d\n", slot);
    } else if (strcmp(t, "host_left") == 0 || strcmp(t, "error") == 0) {
        uint8_t ev[2] = { VITA_WS_EV_DISCONNECTED, 1 };
        vws_q_push_locked(ev, 2);
        vws_logf("[vita/ws] relay event=%s\n", t);
    }
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);

    if (send_beacon_msg[0]) {
        int src = vws_send_frame(fd, 0x1, (const uint8_t *)send_beacon_msg, strlen(send_beacon_msg));
        vws_logf("[vita/ws] beacon frame sent rc=%d len=%u\n", src, (unsigned)strlen(send_beacon_msg));
    }
}

static int vws_worker_thread(SceSize args, void *argp) {
    (void)args; (void)argp;
    char path[128];
    uint32_t my_gen;
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    snprintf(path, sizeof(path), "%s", g_vws_path);
    my_gen = g_vws_gen;
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);

    int fd = -1;
    vws_logf("[vita/ws] connecting ws://%s:%d%s\n", VITA_WS_HOST, VITA_WS_PORT, path);
    int rid = sceNetResolverCreate("psz_dns", NULL, 0);
    if (rid < 0) {
        vws_logf("[vita/ws] sceNetResolverCreate failed rc=0x%08x\n", (unsigned)rid);
        goto fail;
    }

    SceNetInAddr ip;
    memset(&ip, 0, sizeof(ip));
    int rc = sceNetResolverStartNtoa(rid, VITA_WS_HOST, &ip, 0, 0, 0);
    sceNetResolverDestroy(rid);
    if (rc < 0 || g_vws_stop) {
        vws_logf("[vita/ws] DNS resolve failed rc=0x%08x\n", (unsigned)rc);
        goto fail;
    }

    fd = sceNetSocket("psz_ws", SCE_NET_AF_INET, SCE_NET_SOCK_STREAM, 0);
    if (fd < 0) {
        vws_logf("[vita/ws] sceNetSocket failed rc=0x%08x\n", (unsigned)fd);
        goto fail;
    }

    int one = 1;
    int rcv_to = 500000; /* 500ms recv poll timeout so disconnect is instant */
    int snd_to = 5000000;
    sceNetSetsockopt(fd, SCE_NET_IPPROTO_TCP, SCE_NET_TCP_NODELAY, &one, sizeof(one));
    sceNetSetsockopt(fd, SCE_NET_SOL_SOCKET, SCE_NET_SO_RCVTIMEO, &rcv_to, sizeof(rcv_to));
    sceNetSetsockopt(fd, SCE_NET_SOL_SOCKET, SCE_NET_SO_SNDTIMEO, &snd_to, sizeof(snd_to));

    SceNetSockaddrIn sa;
    memset(&sa, 0, sizeof(sa));
    sa.sin_len    = sizeof(sa);
    sa.sin_family = SCE_NET_AF_INET;
    sa.sin_port   = sceNetHtons(VITA_WS_PORT);
    sa.sin_addr   = ip;
    int crc = sceNetConnect(fd, (SceNetSockaddr *)&sa, sizeof(sa));
    if (crc < 0 || g_vws_stop) {
        vws_logf("[vita/ws] sceNetConnect failed rc=0x%08x\n", (unsigned)crc);
        goto fail;
    }

    uint8_t key_raw[16];
    for (int i = 0; i < 4; i++) {
        uint32_t r = vws_rand32();
        memcpy(key_raw + i * 4, &r, 4);
    }
    char key_b64[32];
    vws_b64_encode(key_raw, 16, key_b64);

    char req[512];
    int rlen = snprintf(req, sizeof(req),
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Key: %s\r\n"
        "Sec-WebSocket-Version: 13\r\n\r\n",
        path, VITA_WS_HOST, key_b64);
    if (vws_write_all(fd, (const uint8_t *)req, (size_t)rlen) != 0) {
        vws_logf("[vita/ws] handshake send failed\n");
        goto fail;
    }

    char resp[2048];
    size_t rpos = 0;
    while (rpos + 1 < sizeof(resp)) {
        uint8_t ch = 0;
        if (vws_read_exact(fd, &ch, 1) != 0) {
            vws_logf("[vita/ws] handshake recv failed\n");
            goto fail;
        }
        resp[rpos++] = (char)ch;
        resp[rpos] = '\0';
        if (rpos >= 4 && memcmp(resp + rpos - 4, "\r\n\r\n", 4) == 0) break;
    }
    if (!strstr(resp, " 101 ")) {
        vws_logf("[vita/ws] bad WS upgrade resp: %.60s\n", resp);
        goto fail;
    }
    vws_logf("[vita/ws] upgraded 101 OK (%s)\n", path);

    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    if (my_gen != g_vws_gen || g_vws_stop) {
        sceKernelUnlockLwMutex(&g_vws_mtx, 1);
        goto fail;
    }
    g_vws_fd = fd;
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);

    static uint8_t msg[4096];
    while (!g_vws_stop) {
        uint8_t h2[2];
        if (vws_read_exact(fd, h2, 2) != 0) break;
        uint8_t opcode = h2[0] & 0x0fu;
        int masked = (h2[1] & 0x80u) != 0;
        uint64_t plen = h2[1] & 0x7fu;
        if (plen == 126) {
            uint8_t e[2];
            if (vws_read_exact(fd, e, 2) != 0) break;
            plen = ((uint64_t)e[0] << 8) | e[1];
        } else if (plen == 127) {
            uint8_t e[8];
            if (vws_read_exact(fd, e, 8) != 0) break;
            plen = 0;
            for (int i = 0; i < 8; i++) plen = (plen << 8) | e[i];
        }
        uint8_t mkey[4] = {0, 0, 0, 0};
        if (masked && vws_read_exact(fd, mkey, 4) != 0) break;

        if (plen < sizeof(msg)) {
            if (plen > 0 && vws_read_exact(fd, msg, (size_t)plen) != 0) break;
            if (masked) {
                for (size_t i = 0; i < (size_t)plen; i++) msg[i] ^= mkey[i & 3u];
            }
            if (opcode == 0x1) {
                msg[plen] = '\0';
                vws_logf("[vita/ws] rx text (%uB): %.96s\n", (unsigned)plen, (const char *)msg);
                vws_handle_text(my_gen, fd, (const char *)msg, (size_t)plen);
            } else if (opcode == 0x2) {
                if (plen >= 2 && plen <= 1020) {
                    uint8_t ev[4 + 1020];
                    uint16_t dlen = (uint16_t)(plen - 1);
                    ev[0] = VITA_WS_EV_DATA;
                    ev[1] = msg[0];
                    ev[2] = (uint8_t)(dlen & 0xffu);
                    ev[3] = (uint8_t)(dlen >> 8);
                    memcpy(ev + 4, msg + 1, dlen);
                    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
                    if (my_gen == g_vws_gen) vws_q_push_locked(ev, (uint32_t)(4 + dlen));
                    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
                }
            } else if (opcode == 0x8) {
                break;
            } else if (opcode == 0x9) {
                vws_send_frame(fd, 0xA, msg, (size_t)plen);
            }
        } else {
            uint8_t drain[256];
            uint64_t rem = plen;
            while (rem > 0) {
                size_t chunk = rem > sizeof(drain) ? sizeof(drain) : (size_t)rem;
                if (vws_read_exact(fd, drain, chunk) != 0) break;
                rem -= chunk;
            }
            if (rem > 0) break;
        }
    }

fail:
    if (fd >= 0) sceNetSocketClose(fd);
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    if (my_gen == g_vws_gen) {
        int notify = (g_vws_role != 0);
        g_vws_fd = -1;
        g_vws_role = 0;
        if (notify) {
            uint8_t ev[2] = { VITA_WS_EV_DISCONNECTED, 2 };
            vws_q_push_locked(ev, 2);
        }
    }
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
    return 0;
}

static void vita_ws_disconnect(void) {
    vws_ensure_init();
    g_vws_stop = 1;
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    g_vws_gen++;
    g_vws_role = 0;
    int fd = g_vws_fd;
    g_vws_fd = -1;
    SceUID thr = g_vws_thr;
    g_vws_thr = -1;
    g_vws_q_head = g_vws_q_tail = g_vws_q_cnt = 0;
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);

    if (fd >= 0) sceNetSocketAbort(fd, 0);
    if (thr >= 0) {
        SceUInt to = 1500000;
        sceKernelWaitThreadEnd(thr, NULL, &to);
        sceKernelDeleteThread(thr);
    }
}

static int vws_start(const char *path, int role) {
    vita_ws_disconnect();
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    g_vws_stop = 0;
    g_vws_role = role;
    g_vws_q_head = g_vws_q_tail = g_vws_q_cnt = 0;
    snprintf(g_vws_path, sizeof(g_vws_path), "%s", path);
    SceUID thr = sceKernelCreateThread("psz_ws_thr", vws_worker_thread, 0x10000100, 0x10000, 0, 0, NULL);
    if (thr >= 0) {
        g_vws_thr = thr;
        sceKernelStartThread(thr, 0, NULL);
    } else {
        g_vws_role = 0;
    }
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
    return (thr >= 0) ? 0 : -1;
}

static int vita_ws_host(const uint8_t *beacon, uint32_t beacon_len) {
    vws_ensure_init();
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    memset(g_vws_host_beacon, 0, sizeof(g_vws_host_beacon));
    if (beacon && beacon_len > 0) {
        g_vws_host_beacon_len = beacon_len > 80u ? 80u : beacon_len;
        memcpy(g_vws_host_beacon, beacon, g_vws_host_beacon_len);
    } else {
        g_vws_host_beacon_len = 80u;
    }
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
    return vws_start("/ws/host", 2);
}

static int vita_ws_scan(void) {
    vws_ensure_init();
    return vws_start("/ws/scan", 1);
}

static int vita_ws_join(uint32_t room_idx) {
    vws_ensure_init();
    char path[128];
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    if (room_idx >= (uint32_t)g_vws_room_count || !g_vws_room_ids[room_idx][0]) {
        sceKernelUnlockLwMutex(&g_vws_mtx, 1);
        return -1;
    }
    snprintf(path, sizeof(path), "/ws/join/%s", g_vws_room_ids[room_idx]);
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
    return vws_start(path, 3);
}

static void vita_ws_set_entry(int allow) {
    if (!g_vws_mtx_inited) return;
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    int fd = (g_vws_role == 2) ? g_vws_fd : -1;
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
    if (fd >= 0) {
        const char *msg = allow ? "{\"t\":\"entry\",\"allow\":true}" : "{\"t\":\"entry\",\"allow\":false}";
        int rc = vws_send_frame(fd, 0x1, (const uint8_t *)msg, strlen(msg));
        vws_logf("[vita/ws] set_entry allow=%d rc=%d\n", allow, rc);
    }
}

static int vita_ws_send_binary(const uint8_t *data, uint32_t len) {
    if (!g_vws_mtx_inited || !data || len == 0 || len > 1020u) return -1;
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    int fd = g_vws_fd;
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
    if (fd < 0) return -1;
    return (vws_send_frame(fd, 0x2, data, len) == 0) ? (int)len : -1;
}

static int vita_ws_poll_event(uint8_t *out, uint32_t max_len) {
    if (!g_vws_mtx_inited || !out || max_len == 0) return 0;
    sceKernelLockLwMutex(&g_vws_mtx, 1, NULL);
    if (g_vws_q_cnt == 0) {
        sceKernelUnlockLwMutex(&g_vws_mtx, 1);
        return 0;
    }
    uint32_t n = g_vws_q[g_vws_q_head].len;
    if (n > max_len) n = max_len;
    memcpy(out, g_vws_q[g_vws_q_head].data, n);
    g_vws_q_head = (g_vws_q_head + 1) % VITA_WS_Q_CAP;
    g_vws_q_cnt--;
    sceKernelUnlockLwMutex(&g_vws_mtx, 1);
    return (int)n;
}

#endif /* PSZ_VITA_WS_H */
