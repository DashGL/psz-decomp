# `psz-relay` — Cloudflare Workers Online Multi-Play Relay

Zero-translation WebSocket relay for **Phantasy Star Zero (`psz-decomp`)** Mode 2 Multi-Play, built on **Cloudflare Workers + Durable Objects** (WebSocket Hibernation API).

## Architecture

- **`LobbyDO`** — Tracks open hosted parties (`id`, 80-byte retail PSZ `gameInfo` beacon, player count, open/locked state) and pushes live room lists to players inside PSZ's in-game **Multi-Play → Join Party** (`ov013`) screen.
- **`RoomDO`** — Manages a 4-slot party (`slot 0` = Host, `slots 1..3` = Clients) using PSZ's authentic DS star topology:
  - Host (`slot 0`) binary frames are broadcast to Clients (`slots 1..3`) prefixed with `[0x00]`.
  - Client (`slot k`) binary frames are forwarded to Host (`slot 0`) prefixed with `[k]`, where PSZ's own `FUN_020badc8` processes and rebroadcasts them verbatim.

## Local Testing (Zero Dependencies)

Run the pure-Python stdlib dev relay on LAN or localhost:

```sh
python3 server/dev_relay.py --host 0.0.0.0 --port 8787
```

Point any client at it:
- **macOS / Windows:** `./psz-mac --server ws://127.0.0.1:8787` (or set `net_server = ws://127.0.0.1:8787` in `settings.ini`)
- **Web:** `https://kion-dgl.github.io/psz-decomp/?server=ws://127.0.0.1:8787` (or `http://localhost:8420/?server=ws://127.0.0.1:8787`)

## Deploying to Cloudflare Workers

### Automatic via GitHub Actions (`.github/workflows/deploy-server.yml`)
1. Add two repository secrets in **GitHub → Settings → Secrets and variables → Actions**:
   - `CLOUDFLARE_API_TOKEN` (Workers Scripts: Edit permission)
   - `CLOUDFLARE_ACCOUNT_ID` (from your Cloudflare dashboard)
2. Push any change under `server/` to `main` (or trigger **Deploy Online Relay to Cloudflare Workers** manually from the Actions tab).

### Manual CLI Deploy
```sh
cd server
npm install
npx wrangler login
npm run deploy
```
