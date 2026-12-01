#!/usr/bin/env python3
"""Zero-dependency local Python WebSocket relay matching server/src/index.ts 1:1.

Used for local LAN multiplayer testing and automated 2-player CI verification
without needing wrangler or external pip packages (pure Python 3 stdlib).

Usage:
  python3 server/dev_relay.py --host 0.0.0.0 --port 8787
"""
import argparse
import asyncio
import base64
import hashlib
import json
import secrets
import struct
import time
from urllib.parse import parse_qs, urlparse

WS_MAGIC = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"


class WsConn:
    def __init__(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter):
        self.reader = reader
        self.writer = writer
        self.closed = False

    async def send_frame(self, opcode: int, data: bytes):
        if self.closed:
            return
        hdr = bytearray([0x80 | (opcode & 0x0F)])
        n = len(data)
        if n < 126:
            hdr.append(n)
        elif n < 65536:
            hdr.append(126)
            hdr.extend(struct.pack("!H", n))
        else:
            hdr.append(127)
            hdr.extend(struct.pack("!Q", n))
        try:
            self.writer.write(bytes(hdr) + data)
            await self.writer.drain()
        except Exception:
            self.closed = True

    async def send_text(self, obj: dict):
        await self.send_frame(0x1, json.dumps(obj, separators=(",", ":")).encode("utf-8"))

    async def send_binary(self, data: bytes):
        await self.send_frame(0x2, data)

    async def recv_frame(self):
        while not self.closed:
            b1, b2 = await self.reader.readexactly(2)
            op = b1 & 0x0F
            masked = (b2 & 0x80) != 0
            ln = b2 & 0x7F
            if ln == 126:
                ln = struct.unpack("!H", await self.reader.readexactly(2))[0]
            elif ln == 127:
                ln = struct.unpack("!Q", await self.reader.readexactly(8))[0]
            mask = await self.reader.readexactly(4) if masked else b""
            payload = bytearray(await self.reader.readexactly(ln))
            if masked:
                for i in range(ln):
                    payload[i] ^= mask[i & 3]
            if op == 0x8:
                self.closed = True
                return None, b""
            if op == 0x9:
                await self.send_frame(0xA, bytes(payload))
                continue
            if op == 0xA:
                continue
            return op, bytes(payload)
        return None, b""

    async def close(self):
        if not self.closed:
            self.closed = True
            try:
                self.writer.write(b"\x88\x00")
                await self.writer.drain()
            except Exception:
                pass
        try:
            self.writer.close()
        except Exception:
            pass


class Room:
    def __init__(self, room_id: str, channel: str):
        self.id = room_id
        self.channel = channel
        self.beacon = ""
        self.allow_entry = True
        self.updated_at = time.time()
        self.slots: dict[int, WsConn] = {}


class RelayServer:
    def __init__(self):
        self.rooms: dict[str, Room] = {}
        self.scanners: dict[str, set[WsConn]] = {}

    def open_rooms(self, channel: str):
        out = []
        for r in self.rooms.values():
            if r.channel == channel and 0 in r.slots and r.beacon and r.allow_entry and len(r.slots) < 4:
                out.append({
                    "id": r.id,
                    "beacon": r.beacon,
                    "players": len(r.slots),
                    "allowEntry": r.allow_entry,
                    "updatedAt": int(r.updated_at * 1000),
                })
        out.sort(key=lambda x: -x["updatedAt"])
        return out[:4]

    async def broadcast_lobby(self, channel: str):
        msg = {"t": "rooms", "rooms": self.open_rooms(channel)}
        for ws in list(self.scanners.get(channel, ())):
            await ws.send_text(msg)

    async def handle_client(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter):
        try:
            req_line = (await reader.readline()).decode("utf-8", errors="replace").strip()
            if not req_line:
                writer.close()
                return
            parts = req_line.split(" ")
            method, target = parts[0], parts[1] if len(parts) > 1 else "/"
            headers = {}
            while True:
                ln = (await reader.readline()).decode("utf-8", errors="replace").strip()
                if not ln:
                    break
                if ":" in ln:
                    k, v = ln.split(":", 1)
                    headers[k.strip().lower()] = v.strip()

            parsed = urlparse(target)
            qs = parse_qs(parsed.query)
            channel = (qs.get("channel", ["public"])[0] or "public")[:64]

            if headers.get("upgrade", "").lower() != "websocket":
                if parsed.path in ("/", "/health"):
                    body = json.dumps({"ok": True, "service": "psz-relay-dev", "protocol": 1}).encode()
                elif parsed.path == "/rooms":
                    body = json.dumps({"rooms": self.open_rooms(channel)}).encode()
                else:
                    writer.write(b"HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n")
                    await writer.drain()
                    writer.close()
                    return
                writer.write(
                    b"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n"
                    b"Access-Control-Allow-Origin: *\r\n"
                    + f"Content-Length: {len(body)}\r\n\r\n".encode()
                    + body
                )
                await writer.drain()
                writer.close()
                return

            key = headers.get("sec-websocket-key", "")
            accept = base64.b64encode(hashlib.sha1((key + WS_MAGIC).encode()).digest()).decode()
            writer.write(
                b"HTTP/1.1 101 Switching Protocols\r\n"
                b"Upgrade: websocket\r\n"
                b"Connection: Upgrade\r\n"
                + f"Sec-WebSocket-Accept: {accept}\r\n\r\n".encode()
            )
            await writer.drain()
            ws = WsConn(reader, writer)

            if parsed.path == "/ws/scan":
                self.scanners.setdefault(channel, set()).add(ws)
                await ws.send_text({"t": "rooms", "rooms": self.open_rooms(channel)})
                try:
                    while True:
                        op, data = await ws.recv_frame()
                        if op is None:
                            break
                        if op == 0x1:
                            m = json.loads(data.decode("utf-8"))
                            if m.get("t") == "scan":
                                await ws.send_text({"t": "rooms", "rooms": self.open_rooms(channel)})
                finally:
                    self.scanners.get(channel, set()).discard(ws)
                    await ws.close()
                return

            if parsed.path == "/ws/host":
                rid = secrets.token_hex(6)
                room = Room(rid, channel)
                room.slots[0] = ws
                self.rooms[rid] = room
                print(f"[relay] Host created room {rid} (channel={channel})", flush=True)
                await ws.send_text({"t": "hosted", "room": rid, "slot": 0})
                try:
                    while True:
                        op, data = await ws.recv_frame()
                        if op is None:
                            break
                        if op == 0x1:
                            m = json.loads(data.decode("utf-8"))
                            t = m.get("t")
                            if t == "beacon" and isinstance(m.get("beacon"), str):
                                room.beacon = m["beacon"]
                                room.updated_at = time.time()
                                await self.broadcast_lobby(channel)
                            elif t == "entry" and isinstance(m.get("allow"), bool):
                                room.allow_entry = m["allow"]
                                room.updated_at = time.time()
                                await self.broadcast_lobby(channel)
                        elif op == 0x2 and data:
                            framed = bytes([0]) + data
                            for s, peer in list(room.slots.items()):
                                if s != 0:
                                    await peer.send_binary(framed)
                finally:
                    room.slots.pop(0, None)
                    for s, peer in list(room.slots.items()):
                        await peer.send_text({"t": "host_left"})
                        await peer.close()
                    self.rooms.pop(rid, None)
                    print(f"[relay] Host closed room {rid}", flush=True)
                    await self.broadcast_lobby(channel)
                    await ws.close()
                return

            if parsed.path.startswith("/ws/join/"):
                rid = parsed.path[len("/ws/join/"):]
                room = self.rooms.get(rid)
                if not room or 0 not in room.slots or not room.allow_entry:
                    await ws.send_text({"t": "error", "msg": "room unavailable"})
                    await ws.close()
                    return
                slot = next((s for s in (1, 2, 3) if s not in room.slots), -1)
                if slot < 0:
                    await ws.send_text({"t": "error", "msg": "room full"})
                    await ws.close()
                    return
                room.slots[slot] = ws
                room.updated_at = time.time()
                print(f"[relay] Client joined room {rid} as slot {slot}", flush=True)
                await ws.send_text({"t": "joined", "room": rid, "slot": slot})
                if 0 in room.slots:
                    await room.slots[0].send_text({"t": "peer_join", "slot": slot})
                await self.broadcast_lobby(room.channel)
                try:
                    while True:
                        op, data = await ws.recv_frame()
                        if op is None:
                            break
                        if op == 0x2 and data:
                            host = room.slots.get(0)
                            if host:
                                await host.send_binary(bytes([slot]) + data)
                finally:
                    room.slots.pop(slot, None)
                    room.updated_at = time.time()
                    host = room.slots.get(0)
                    if host:
                        await host.send_text({"t": "peer_leave", "slot": slot})
                    print(f"[relay] Client slot {slot} left room {rid}", flush=True)
                    await self.broadcast_lobby(room.channel)
                    await ws.close()
                return

            await ws.close()
        except (asyncio.IncompleteReadError, ConnectionResetError, BrokenPipeError):
            pass
        except Exception as e:
            print(f"[relay] connection error: {e}", flush=True)


async def run_server(host: str, port: int):
    relay = RelayServer()
    srv = await asyncio.start_server(relay.handle_client, host, port)
    print(f"[psz-relay-dev] Listening on ws://{host}:{port}", flush=True)
    async with srv:
        await srv.serve_forever()


def main():
    ap = argparse.ArgumentParser(description="Local dev WebSocket relay for PSZ Multi-Play")
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=8787)
    args = ap.parse_args()
    asyncio.run(run_server(args.host, args.port))


if __name__ == "__main__":
    main()
