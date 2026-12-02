#!/usr/bin/env python3
"""No-cache local HTTP server for the PSZ WebAssembly port (port/web/).

Always sends Cache-Control: no-store headers so browser refreshes immediately
pick up newly rebuilt index.html, psz_web.wasm, and CC0 prompt assets.
"""
import argparse
import functools
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DEFAULT_DIR = REPO / "port" / "web"


class NoCacheHandler(SimpleHTTPRequestHandler):
    extensions_map = {
        **SimpleHTTPRequestHandler.extensions_map,
        ".wasm": "application/wasm",
        ".js": "application/javascript; charset=utf-8",
        ".mjs": "application/javascript; charset=utf-8",
        ".html": "text/html; charset=utf-8",
        ".css": "text/css; charset=utf-8",
        ".png": "image/png",
        ".svg": "image/svg+xml",
        ".json": "application/json; charset=utf-8",
    }

    def end_headers(self):
        self.send_header("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0")
        self.send_header("Pragma", "no-cache")
        self.send_header("Expires", "0")
        super().end_headers()


class ReusableThreadingHTTPServer(ThreadingHTTPServer):
    allow_reuse_address = True


def main():
    ap = argparse.ArgumentParser(description="Serve port/web/ with no-cache headers.")
    ap.add_argument("--port", type=int, default=8420)
    ap.add_argument("--bind", default="0.0.0.0")
    ap.add_argument("--directory", type=Path, default=DEFAULT_DIR)
    args = ap.parse_args()

    directory = args.directory.resolve()
    handler = functools.partial(NoCacheHandler, directory=str(directory))
    srv = ReusableThreadingHTTPServer((args.bind, args.port), handler)
    print(f"Serving {directory} (no-cache) on http://localhost:{args.port}/", flush=True)
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        srv.server_close()


if __name__ == "__main__":
    main()
