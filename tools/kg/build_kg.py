#!/usr/bin/env python3
"""Clean-room Baseline Code + Asset Knowledge Graph builder for Phantasy Star Zero.

Indexes:
  1. Code Graph: every function in src/ (arm9 + ov000..ov031), src-readable/,
     port/shim/, port/host_*, and port/build/auto_stubs.c, with static CALLS,
     REFS_DATA, layer classification (config/symbol_map.json), and status.
  2. Complete Retail Asset Graph (scanned locally from --rom; clean-room metadata
     only — zero retail bytes or text written): all 6,676 NitroFS files plus
     recursive ZPR (PRS^0x95) decompression and inner NARC / ZARC / SDAT member
     classification across models, textures, 2D sprites, maps/sets, quests/tables,
     sound (SSEQ/SSAR/SBNK/SWAV/STRM), and cutscenes (FMV .mods, VN ov017, 3D cam).
  3. Loader -> Asset edges (static path/pattern matching + optional dynamic
     [FS/NDS] open OK: logs from tools/port/e2e_regression.py).
  4. E2E Regression Coverage links (13 stages -> subsystems, GameStates, categories).

Outputs (into --out, default build/kg/, gitignored):
  - psz_kg.sqlite        SQLite knowledge graph for instant impact & diff queries
  - summary.md           Clean-room executive dashboard & subsystem/asset map
  - migration_matrix.md  Open-format migration scope, blast radius & modding unlocks
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sqlite3
import struct
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

RE_FUN_DEF = re.compile(r"\b(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})\s*\(")
RE_FUN_CALL = re.compile(r"\b(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})\b")
RE_DATA_REF = re.compile(r"\b((?:DAT|G|D|UNK|data)_(?:overlay_\d+__)?[0-9a-fA-F]{8})\b")
RE_ROM_STR = re.compile(r'"([a-zA-Z0-9_/%.-]+\.(?:narc|zarc|sdat|rel|bin|mods|zbb|dnr|dscse|ntft|ntfp|ncgr|nclr|nscr|ncer|nanr|nsbmd|nsbtx|nsbca|nsbta|nftr|txt|dat))"')

# Clean-room classification of NitroFS assets into open-format migration categories
MIGRATION_CATEGORIES: dict[str, dict] = {
    "sound_music_sfx": {
        "label": "Sound (BGM, Dynamic Stage Music, SFX, Vocal STRM)",
        "target_formats": ".ogg/.wav + .sf2/.mid + bgm_rules.json + sfx_manifest.json",
        "modding_unlock": "Custom OST/BGM replacements, orchestrated soundtracks, custom voice/SFX packs",
        "e2e_stages": ["audio_rom", "audio_fps60", "facilities", "story"],
        "gamestates": ["GS0:Title", "GS1:Gameplay", "GS3:Menu", "GS8:Facilities", "GS9:CharCreate", "GS12:Events", "GS13:Ending"],
    },
    "cutscenes_fmv": {
        "label": "FMV Video Cutscenes (Actimagine Mobiclip .mods)",
        "target_formats": ".mp4/.webm (H.264/VP9 + Opus) + subtitles/credits .json",
        "modding_unlock": "HD/AI-upscaled FMV cutscenes, native GPU video decode (Vita SceAvPlayer / Web / SDL2), custom openings",
        "e2e_stages": ["charcreate"],
        "gamestates": ["GS7:Movie"],
    },
    "cutscenes_vn": {
        "label": "Visual Novel Story/NPC Cutscenes & Ending (ov017 / ov006)",
        "target_formats": ".json (scripts, branches, dialog, speaker cues) + .png (portraits, backgrounds, frames)",
        "modding_unlock": "Fan translations, custom story episodes, custom NPC dialogs & portraits, HD VN art",
        "e2e_stages": ["events", "npcs", "charcreate", "charcreate_races"],
        "gamestates": ["GS12:Events", "GS13:Ending"],
    },
    "cutscenes_3d_cam": {
        "label": "In-Engine 3D Boss/Event Camera Tracks (camera/)",
        "target_formats": ".json (camera spline keyframes + timing triggers)",
        "modding_unlock": "Custom boss intro/defeat cinematics and widescreen camera framing",
        "e2e_stages": ["story", "side"],
        "gamestates": ["GS1:Gameplay"],
    },
    "maps_scenes_sets": {
        "label": "Maps, Rooms, Collision, Props & Entity Placements (scene/ set/ object/)",
        "target_formats": ".glb (room/prop meshes) + .png (lightmaps/tiles) + .json (collision, portals, spawns, triggers)",
        "modding_unlock": "Custom maps, custom dungeons, remixed enemy/box placements, HD environment packs",
        "e2e_stages": ["story", "side", "tower", "facilities", "netplay"],
        "gamestates": ["GS1:Gameplay"],
    },
    "quests_tables_data": {
        "label": "Quests, Items, Drops, Enemy Deploys, Shops & APCs (quest/ item/ enemy/deploy/ apc/ chat/ counter/)",
        "target_formats": ".json (quests, weapons, armor, drops, enemy stats/deploys, shops, APC loadouts)",
        "modding_unlock": "Custom quests, rebalance mods, custom drop tables, custom weapons/items, difficulty mods",
        "e2e_stages": ["story", "side", "tower", "facilities", "npcs"],
        "gamestates": ["GS1:Gameplay", "GS8:Facilities"],
    },
    "3d_models_anims": {
        "label": "3D Character, Weapon, Enemy & Boss Models/Animations (player/ enemy/ item/ ending/model/)",
        "target_formats": ".glb (glTF 2.0 rigged meshes + skeletal/UV/material animations)",
        "modding_unlock": "Custom player outfits/races, HD character/enemy/boss models, custom weapons & animations",
        "e2e_stages": ["charcreate_all", "story", "side", "tower"],
        "gamestates": ["GS1:Gameplay", "GS9:CharCreate", "GS13:Ending"],
    },
    "3d_textures": {
        "label": "Standalone 3D Texture Packs (.nsbtx / .ntft+.ntfp)",
        "target_formats": ".png (RGBA8888 textures + material metadata .json)",
        "modding_unlock": "Drop-in 2x/4x/8x HD texture packs across all characters, enemies, items, and worlds",
        "e2e_stages": ["charcreate_all", "story", "side", "events"],
        "gamestates": ["GS0:Title", "GS1:Gameplay", "GS9:CharCreate", "GS12:Events"],
    },
    "2d_sprites_ui": {
        "label": "2D HUD, Menus, Icons, Title & Bitmap Font (sprite/ titleseq/ font.nftr)",
        "target_formats": ".png (HD UI sprites & button prompt atlases) + .json layout + .ttf/.otf font",
        "modding_unlock": "Single-screen 16:9 HUD, Xbox/PlayStation/Nintendo button prompts, HD menus & crisp fonts",
        "e2e_stages": ["gates", "charcreate", "facilities", "npcs", "audio_fps60"],
        "gamestates": ["GS0:Title", "GS1:Gameplay", "GS3:Menu", "GS8:Facilities", "GS9:CharCreate", "GS14:Logos"],
    },
    "legacy_sdk_blob": {
        "label": "Legacy DS Wi-Fi / DWC Blobs (dwc/)",
        "target_formats": "Replaced natively (WebSocket / LAN netplay — zero ROM asset needed)",
        "modding_unlock": "Cross-platform online co-op & LAN play without Nintendo WFC",
        "e2e_stages": ["netplay"],
        "gamestates": ["GS3:Menu", "GS1:Gameplay"],
    },
}


def decompress_prs(src: bytes, decomp_sz: int, xor_key: int = 0x95, max_out: int | None = None) -> bytes | None:
    """Decompress PSZ Sega PRS LZ77 stream with optional XOR key (matching FUN_020c51dc / FUN_020c5168)."""
    if decomp_sz <= 0 or decomp_sz > 32 * 1024 * 1024:
        return None
    src_len = len(src)
    pos = 0
    ctrl = 0
    ctrl_left = 1
    out = bytearray()
    limit = min(decomp_sz + 64, max_out) if max_out is not None else (decomp_sz + 64)

    def get_byte() -> int:
        nonlocal pos
        if pos >= src_len:
            return 0
        b = src[pos] ^ xor_key
        pos += 1
        return b

    def get_bit() -> int:
        nonlocal ctrl, ctrl_left
        ctrl_left -= 1
        if ctrl_left == 0:
            ctrl = get_byte()
            ctrl_left = 8
        bit = ctrl & 1
        ctrl >>= 1
        return bit

    try:
        while len(out) < limit and pos <= src_len:
            while get_bit():
                out.append(get_byte())
                if len(out) >= limit:
                    break
            if len(out) >= limit:
                break
            if get_bit():
                b1 = get_byte()
                b2 = get_byte()
                if (b1 | b2) == 0:
                    break
                off = ((b2 << 5) + (b1 >> 3)) - 0x2000
                length = (b1 & 7) + 2 if (b1 & 7) else (get_byte() + 10)
            else:
                b1 = get_bit()
                b2 = get_bit()
                length = (b1 << 1) + 2 + b2
                off = get_byte() - 0x100
            for _ in range(length):
                idx = len(out) + off
                out.append(out[idx] if 0 <= idx < len(out) else 0)
                if len(out) >= limit:
                    break
    except Exception:
        return None
    return bytes(out)


def decompress_zpr(raw: bytes, max_out: int | None = None) -> bytes | None:
    """Decompress PSZ ZPR\\0 container (Sega PRS LZ77 XOR 0x95, matching FUN_020c51dc)."""
    if len(raw) <= 16 or raw[:4] != b"ZPR\x00":
        return None
    decomp_sz = struct.unpack_from("<I", raw, 8)[0]
    return decompress_prs(raw[16:], decomp_sz, xor_key=0x95, max_out=max_out)


def magic_tag(buf: bytes) -> str:
    """Identify known binary asset formats by magic header only (clean-room: never leaks text)."""
    if len(buf) < 4:
        return "RAW"
    m = buf[:4]
    known = {
        b"BMD0": "NSBMD",
        b"BTX0": "NSBTX",
        b"BCA0": "NSBCA",
        b"BTA0": "NSBTA",
        b"BMA0": "NSBMA",
        b"BTP0": "NSBTP",
        b"BVA0": "NSBVA",
        b"NARC": "NARC",
        b"ZARC": "ZARC",
        b"SDAT": "SDAT",
        b"MODS": "MODS",
        b"DSIF": "DSIF_REL",
        b"RGCN": "NCGR",
        b"RLCN": "NCLR",
        b"RCSN": "NSCR",
        b"RECN": "NCER",
        b"RNAN": "NANR",
        b"RTFN": "NFTR",
        b"RCMN": "NMCR",
        b"RAMN": "NMAR",
        b"SSEQ": "SSEQ",
        b"SSAR": "SSAR",
        b"SBNK": "SBNK",
        b"SWAR": "SWAR",
        b"STRM": "STRM",
        b"ZPR\x00": "ZPR",
    }
    return known.get(m, "RAW")


def unpack_narc_members(buf: bytes) -> list[tuple[str, str, int]]:
    """Return list of (member_name, inner_format, byte_size) from a NARC buffer."""
    if len(buf) < 0x1C or buf[:4] != b"NARC":
        return []
    # Find BTAF, BTNF, GMIF chunks
    pos = struct.unpack_from("<H", buf, 12)[0]
    btaf = btnf = gmif = None
    while pos + 8 <= len(buf):
        tag = buf[pos : pos + 4]
        csz = struct.unpack_from("<I", buf, pos + 4)[0]
        if csz < 8:
            break
        if tag == b"BTAF":
            btaf = (pos, csz)
        elif tag == b"BTNF":
            btnf = (pos, csz)
        elif tag == b"GMIF":
            gmif = (pos, csz)
        pos += csz
    if not btaf or not gmif:
        return []
    fcnt = struct.unpack_from("<I", buf, btaf[0] + 8)[0]
    # Try reading names from BTNF root directory if present
    names: dict[int, str] = {}
    if btnf and btnf[1] > 16:
        bpos = btnf[0] + 8
        sub_off, first_id = struct.unpack_from("<IH", buf, bpos)
        np = bpos + sub_off
        fid = first_id
        while np < btnf[0] + btnf[1]:
            ln = buf[np]
            np += 1
            if ln == 0:
                break
            if ln & 0x80:
                np += (ln & 0x7F) + 2
            else:
                names[fid] = buf[np : np + ln].decode("ascii", "replace")
                np += ln
                fid += 1
    out = []
    gbase = gmif[0] + 8
    for i in range(fcnt):
        if btaf[0] + 12 + (i + 1) * 8 > len(buf):
            break
        s, e = struct.unpack_from("<II", buf, btaf[0] + 12 + i * 8)
        sub = buf[gbase + s : gbase + e]
        mname = names.get(i, f"entry_{i:03d}")
        fmt = magic_tag(sub)
        if fmt == "RAW" and "." in mname:
            fmt = mname.rsplit(".", 1)[1].upper()
        out.append((mname, fmt, len(sub)))
    return out


def unpack_zarc_members(buf: bytes) -> list[tuple[str, str, int]]:
    """Inspect ZARC (PSZ indexed archive, matching FUN_020c3d58 / FUN_020c3e54) members."""
    if len(buf) < 0x20 or buf[:4] != b"ZARC":
        return []
    # Header: 0x00 'ZARC', 0x04 ver, 0x08 file_sz, 0x0C tbl_off (0x20), 0x10 count, 0x14 stride (0x40)
    toff, count, stride = struct.unpack_from("<III", buf, 0x0C)
    if count > 8192 or stride < 16 or stride > 256:
        return []
    out = []
    for i in range(count):
        eoff = toff + i * stride
        if eoff + 16 > len(buf):
            break
        off, csz, dsz, key = struct.unpack_from("<IIII", buf, eoff)
        raw_name = buf[eoff + 16 : min(eoff + stride, len(buf))].split(b"\x00", 1)[0]
        mname = raw_name.decode("ascii", "replace").strip() or f"zentry_{i:03d}"
        if off == 0 or off + csz > len(buf) or csz == 0:
            continue
        sub = buf[off : off + csz]
        real_sz = dsz if dsz else csz
        hdr = sub[:16]
        if dsz:
            dec = decompress_prs(sub, dsz, xor_key=(key & 0xFF), max_out=16)
            if dec is not None:
                hdr = dec
        elif sub[:4] == b"ZPR\x00":
            real_sz = struct.unpack_from("<I", sub, 8)[0]
            dec = decompress_zpr(sub, max_out=16)
            if dec is not None:
                hdr = dec
        fmt = magic_tag(hdr)
        if fmt == "RAW" and "." in mname:
            fmt = mname.rsplit(".", 1)[1].upper()
        out.append((mname, fmt, real_sz))
    return out


def unpack_sdat_members(buf: bytes) -> list[tuple[str, str, int]]:
    """Inspect SDAT sound archive entries (SSEQ, SSAR, SBNK, SWAR/SWAV, STRM)."""
    if len(buf) < 0x40 or buf[:4] != b"SDAT":
        return []
    info_off, _, fat_off = struct.unpack_from("<III", buf, 0x18)
    rec_off = struct.unpack_from("<8I", buf, info_off + 8)
    out: list[tuple[str, str, int]] = []

    def get_file(fid: int) -> bytes:
        fo, fs = struct.unpack_from("<II", buf, fat_off + 12 + fid * 16)
        return buf[fo : fo + fs]

    for ti, label in ((0, "SSEQ"), (1, "SSAR"), (2, "SBNK"), (3, "SWAR"), (7, "STRM")):
        ro = rec_off[ti]
        if not ro:
            continue
        t = info_off + ro
        cnt = struct.unpack_from("<I", buf, t)[0]
        for i in range(cnt):
            eo = struct.unpack_from("<I", buf, t + 4 + i * 4)[0]
            if not eo:
                continue
            fid = struct.unpack_from("<H", buf, info_off + eo)[0]
            f = get_file(fid)
            out.append((f"{label}_{i:03d}", label, len(f)))
            if label == "SWAR" and f[:4] == b"SWAR" and len(f) >= 0x3C:
                wcnt = struct.unpack_from("<I", f, 0x38)[0]
                offs = struct.unpack_from(f"<{wcnt}I", f, 0x3C) if 0x3C + wcnt * 4 <= len(f) else ()
                for wi, wo in enumerate(offs):
                    wnext = offs[wi + 1] if wi + 1 < len(offs) else len(f)
                    wsz = max(0, wnext - wo)
                    out.append((f"SWAR_{i:03d}_W{wi:03d}", "SWAV", wsz))
    return out


def classify_asset_category(path: str, ext: str, inner_fmt: str) -> str:
    top = path.split("/")[0].lower() if "/" in path else ""
    p = path.lower()
    if top == "sound":
        return "sound_music_sfx"
    if top == "movie":
        return "cutscenes_fmv"
    if top in ("event", "ending"):
        if ext in (".nsbmd", ".nsbca"):
            return "3d_models_anims"
        return "cutscenes_vn"
    if top == "camera":
        return "cutscenes_3d_cam"
    if top == "dwc":
        return "legacy_sdk_blob"
    if top in ("sprite", "titleseq") or ext in (".ncgr", ".nclr", ".nscr", ".ncer", ".nanr", ".nftr", ".nmcr", ".nmar", ".dscse"):
        return "2d_sprites_ui"
    if top in ("quest", "apc", "chat", "counter", "common") or "deploy" in p or "/drop/" in p or "/text/" in p:
        return "quests_tables_data"
    if top == "item":
        if ext in (".rel", ".bin") or "prm" in p or "param" in p or "drop" in p or "id.narc" in p:
            return "quests_tables_data"
        if ext == ".nsbtx" or "_tex" in p:
            return "3d_textures"
        return "3d_models_anims"
    if top in ("scene", "set", "object"):
        if top == "set" or ext == ".rel" or "/text/" in p:
            return "maps_scenes_sets"
        if ext == ".nsbtx":
            return "3d_textures"
        return "maps_scenes_sets"
    if top in ("player", "enemy"):
        if ext == ".rel":
            return "quests_tables_data"
        if ext == ".nsbtx" or "_tex" in p:
            return "3d_textures"
        return "3d_models_anims"
    if ext == ".nsbtx" or ext in (".ntft", ".ntfp"):
        return "3d_textures"
    if ext in (".nsbmd", ".nsbca", ".nsbta"):
        return "3d_models_anims"
    if ext in (".rel", ".bin", ".dat", ".txt", ".dnr"):
        return "quests_tables_data"
    return "2d_sprites_ui"


def init_db(db_path: Path) -> sqlite3.Connection:
    if db_path.exists():
        db_path.unlink()
    conn = sqlite3.connect(str(db_path))
    conn.executescript(
        """
        CREATE TABLE functions (
            name TEXT PRIMARY KEY,
            module TEXT NOT NULL,
            addr INTEGER,
            layer TEXT NOT NULL,
            status TEXT NOT NULL,
            subsystem TEXT NOT NULL,
            source_path TEXT NOT NULL,
            loc INTEGER NOT NULL
        );
        CREATE TABLE call_edges (
            caller TEXT NOT NULL,
            callee TEXT NOT NULL
        );
        CREATE TABLE data_refs (
            func_name TEXT NOT NULL,
            symbol TEXT NOT NULL
        );
        CREATE TABLE assets (
            path TEXT PRIMARY KEY,
            fid INTEGER NOT NULL,
            top_dir TEXT NOT NULL,
            ext TEXT NOT NULL,
            size_bytes INTEGER NOT NULL,
            decomp_bytes INTEGER NOT NULL,
            compressed_zpr INTEGER NOT NULL,
            raw_magic TEXT NOT NULL,
            inner_format TEXT NOT NULL,
            category TEXT NOT NULL,
            target_format TEXT NOT NULL,
            sha256 TEXT NOT NULL,
            inner_count INTEGER NOT NULL,
            e2e_hits INTEGER NOT NULL DEFAULT 0
        );
        CREATE TABLE asset_members (
            asset_path TEXT NOT NULL,
            member_name TEXT NOT NULL,
            member_format TEXT NOT NULL,
            size_bytes INTEGER NOT NULL
        );
        CREATE TABLE loader_links (
            func_name TEXT NOT NULL,
            pattern TEXT NOT NULL,
            category TEXT NOT NULL,
            source TEXT NOT NULL
        );
        CREATE TABLE categories (
            id TEXT PRIMARY KEY,
            label TEXT NOT NULL,
            target_formats TEXT NOT NULL,
            modding_unlock TEXT NOT NULL,
            e2e_stages TEXT NOT NULL,
            gamestates TEXT NOT NULL
        );
        CREATE INDEX idx_calls_caller ON call_edges(caller);
        CREATE INDEX idx_calls_callee ON call_edges(callee);
        CREATE INDEX idx_assets_cat ON assets(category);
        CREATE INDEX idx_assets_dir ON assets(top_dir);
        CREATE INDEX idx_members_asset ON asset_members(asset_path);
        CREATE INDEX idx_members_fmt ON asset_members(member_format);
        CREATE INDEX idx_funcs_mod ON functions(module);
        CREATE INDEX idx_funcs_sub ON functions(subsystem);
        """
    )
    return conn


def classify_func_subsystem(name: str, module: str, addr: int | None, regions: list[dict], source_path: str) -> tuple[str, str]:
    if source_path.startswith("port/host_"):
        return "port_host", "host_platform"
    if source_path.startswith("port/shim/"):
        stem = Path(source_path).stem
        if "snd" in stem:
            return "port_shim", "sound_music_sfx"
        if "ov017" in stem:
            return "port_shim", "cutscenes_vn"
        if "ov006" in stem:
            return "port_shim", "cutscenes_vn"
        if "ov012" in stem:
            return "port_shim", "quests_tables_data"
        if "ov004" in stem:
            return "port_shim", "maps_scenes_sets"
        if "fps60" in stem:
            return "port_shim", "3d_models_anims"
        if "net" in stem or "ov013" in stem:
            return "port_shim", "legacy_sdk_blob"
        return "port_shim", "2d_sprites_ui"

    # Overlay-based subsystem assignment
    if module.startswith("ov"):
        ov_num = int(module[2:])
        if ov_num in (19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31):
            return "game_logic", "3d_models_anims"
        if ov_num in (17, 6):
            return "game_logic", "cutscenes_vn"
        if ov_num == 16:
            return "game_logic", "cutscenes_fmv"
        if ov_num in (0, 10, 11, 14, 15, 18):
            return "game_logic", "2d_sprites_ui"
        if ov_num == 12:
            return "game_logic", "quests_tables_data"
        if ov_num in (4,):
            return "game_logic", "maps_scenes_sets"
        if ov_num in (8, 13):
            return "game_logic", "legacy_sdk_blob"
        return "game_logic", "quests_tables_data"

    # ARM9 address-based layer from config/symbol_map.json + known subsystem ranges
    layer = "game_logic"
    if addr is not None:
        for reg in regions:
            s = int(reg["start"], 16)
            e = int(reg["end"], 16)
            if s <= addr < e:
                layer = reg["layer"]
                break
        if 0x0200D400 <= addr < 0x02010500 or 0x02070B00 <= addr < 0x02071000 or 0x02090B00 <= addr < 0x02091700 or 0x020C1400 <= addr < 0x020C2000:
            return layer, "sound_music_sfx"
        if 0x0203E700 <= addr < 0x0203EC00 or 0x020BF800 <= addr < 0x020C1400:
            return layer, "3d_textures"
        if 0x02033000 <= addr < 0x02041500:
            return layer, "3d_models_anims"
        if 0x02041500 <= addr < 0x02051000:
            return layer, "maps_scenes_sets"
        if 0x020A0700 <= addr < 0x020A1000:
            return layer, "cutscenes_3d_cam"
        if 0x0206D000 <= addr < 0x02070B00 or 0x02084000 <= addr < 0x020A0700:
            return layer, "quests_tables_data"
        if 0x020C2000 <= addr < 0x020C5000:
            return layer, "2d_sprites_ui"
        if 0x02079000 <= addr < 0x0207A000:
            return layer, "cutscenes_fmv"
    return layer, "core_engine"


def index_code(conn: sqlite3.Connection) -> dict[str, int]:
    sym_map = json.loads((REPO_ROOT / "config/symbol_map.json").read_text(encoding="utf-8"))
    regions = sym_map.get("arm9_regions", [])

    readable_names: set[str] = set()
    readable_dir = REPO_ROOT / "src-readable"
    if readable_dir.is_dir():
        for p in readable_dir.rglob("*.c"):
            readable_names.add(p.stem)

    # Track stubs in port/build/auto_stubs.c
    stub_names: set[str] = set()
    auto_stubs = REPO_ROOT / "port/build/auto_stubs.c"
    if auto_stubs.is_file():
        for m in RE_FUN_DEF.finditer(auto_stubs.read_text(encoding="utf-8", errors="ignore")):
            stub_names.add(m.group(1))

    funcs_rows = []
    call_rows = []
    data_rows = []
    loader_rows = []
    seen_funcs: set[str] = set()

    # 1. Index port/shim/*.c first (overrides for native port)
    for p in sorted((REPO_ROOT / "port/shim").glob("*.c")):
        rel = str(p.relative_to(REPO_ROOT))
        txt = p.read_text(encoding="utf-8", errors="ignore")
        defs = list(re.finditer(r"(?m)^(?:static\s+)?[a-zA-Z0-9_* ]+?\b(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})\s*\([^;]*\)\s*\{", txt))
        for idx, m in enumerate(defs):
            fname = m.group(1)
            start = m.start()
            end = defs[idx + 1].start() if idx + 1 < len(defs) else len(txt)
            body = txt[start:end]
            mod = f"ov{int(fname.split('_')[2]):03d}" if fname.startswith("FUN_overlay_") else "arm9"
            addr = int(fname[-8:], 16)
            layer, subsys = classify_func_subsystem(fname, mod, addr, regions, rel)
            if fname not in seen_funcs:
                seen_funcs.add(fname)
                funcs_rows.append((fname, mod, addr, layer, "shimmed", subsys, rel, body.count("\n") + 1))
            for cm in RE_FUN_CALL.finditer(body):
                c = cm.group(1)
                if c != fname:
                    call_rows.append((fname, c))
            for dm in RE_DATA_REF.finditer(body):
                data_rows.append((fname, dm.group(1)))
            for sm in RE_ROM_STR.finditer(body):
                pat = sm.group(1)
                ext = "." + pat.rsplit(".", 1)[1].lower()
                loader_rows.append((fname, pat, classify_asset_category(pat, ext, ""), "shim_literal"))

    # 2. Index matched src/arm9/*.c and src/ov*/*.c
    for src_sub in sorted((REPO_ROOT / "src").iterdir()):
        if not src_sub.is_dir():
            continue
        mod = src_sub.name
        for p in sorted(src_sub.glob("*.c")):
            fname = p.stem
            if fname in seen_funcs:
                continue
            rel = str(p.relative_to(REPO_ROOT))
            txt = p.read_text(encoding="utf-8", errors="ignore")
            addr = int(fname[-8:], 16) if re.search(r"[0-9a-fA-F]{8}$", fname) else None
            layer, subsys = classify_func_subsystem(fname, mod, addr, regions, rel)
            status = "matched+readable" if fname in readable_names else "matched"
            seen_funcs.add(fname)
            funcs_rows.append((fname, mod, addr, layer, status, subsys, rel, txt.count("\n") + 1))
            for cm in RE_FUN_CALL.finditer(txt):
                c = cm.group(1)
                if c != fname:
                    call_rows.append((fname, c))
            for dm in RE_DATA_REF.finditer(txt):
                data_rows.append((fname, dm.group(1)))
            for sm in RE_ROM_STR.finditer(txt):
                pat = sm.group(1)
                ext = "." + pat.rsplit(".", 1)[1].lower()
                loader_rows.append((fname, pat, classify_asset_category(pat, ext, ""), "src_literal"))

    # 3. Record remaining stubs
    for fname in sorted(stub_names):
        if fname in seen_funcs:
            continue
        mod = f"ov{int(fname.split('_')[2]):03d}" if fname.startswith("FUN_overlay_") else "arm9"
        addr = int(fname[-8:], 16)
        layer, subsys = classify_func_subsystem(fname, mod, addr, regions, "port/build/auto_stubs.c")
        seen_funcs.add(fname)
        funcs_rows.append((fname, mod, addr, layer, "stubbed", subsys, "port/build/auto_stubs.c", 1))

    # 4. Known curated loader->asset bindings from notes/asset-subsystem-map.md
    curated = [
        ("FUN_0203fb00", "enemy/*.narc", "3d_models_anims", "rosetta"),
        ("FUN_0204641c", "item/weapon.zarc", "3d_models_anims", "rosetta"),
        ("FUN_020843e8", "item/*prm.rel", "quests_tables_data", "rosetta"),
        ("FUN_020847c8", "item/wpneqprm.zarc", "quests_tables_data", "rosetta"),
        ("FUN_0209b030", "item/drop/*.narc", "quests_tables_data", "rosetta"),
        ("FUN_02050148", "object/*_{mdl,tex}.narc", "maps_scenes_sets", "rosetta"),
        ("FUN_02041574", "scene/*", "maps_scenes_sets", "rosetta"),
        ("FUN_02041574", "set/*", "maps_scenes_sets", "rosetta"),
        ("FUN_0203f214", "player/*", "3d_models_anims", "rosetta"),
        ("FUN_0203e72c", "player/*_tex.zarc", "3d_textures", "rosetta"),
        ("FUN_020910bc", "sound/sound_data_bgm*.sdat", "sound_music_sfx", "rosetta"),
        ("FUN_02070c08", "sound/stage*.rel", "sound_music_sfx", "rosetta"),
        ("FUN_020c1a08", "sound/sound_data_se*.sdat", "sound_music_sfx", "rosetta"),
        ("FUN_overlay_17__02120b74", "event/*", "cutscenes_vn", "rosetta"),
        ("FUN_overlay_6__0211e640", "ending/*", "cutscenes_vn", "rosetta"),
        ("FUN_020a0878", "camera/z_*_cam.narc", "cutscenes_3d_cam", "rosetta"),
        ("FUN_02079308", "movie/*.mods", "cutscenes_fmv", "rosetta"),
        ("FUN_020c2438", "sprite/*", "2d_sprites_ui", "rosetta"),
    ]
    loader_rows.extend(curated)

    conn.executemany("INSERT INTO functions VALUES (?,?,?,?,?,?,?,?)", funcs_rows)
    conn.executemany("INSERT INTO call_edges VALUES (?,?)", call_rows)
    conn.executemany("INSERT INTO data_refs VALUES (?,?)", data_rows)
    conn.executemany("INSERT INTO loader_links VALUES (?,?,?,?)", loader_rows)
    conn.commit()
    return {
        "functions": len(funcs_rows),
        "call_edges": len(call_rows),
        "data_refs": len(data_rows),
        "stubs": sum(1 for r in funcs_rows if r[4] == "stubbed"),
        "shimmed": sum(1 for r in funcs_rows if r[4] == "shimmed"),
        "readable": sum(1 for r in funcs_rows if "readable" in r[4]),
    }


def collect_e2e_open_hits(logs_dir: Path | None) -> Counter:
    hits: Counter = Counter()
    if not logs_dir or not logs_dir.is_dir():
        return hits
    pat = re.compile(r"\[FS/NDS\] open OK:\s*([^\s(]+)")
    for p in logs_dir.rglob("*.log"):
        txt = p.read_text(encoding="utf-8", errors="ignore")
        for m in pat.finditer(txt):
            hits[m.group(1).lstrip("/").lower()] += 1
    return hits


def index_rom_assets(conn: sqlite3.Connection, rom_path: Path, e2e_hits: Counter) -> dict[str, int]:
    rom = rom_path.read_bytes()
    fnt_off, _, fat_off, _ = struct.unpack_from("<IIII", rom, 0x40)

    files: list[tuple[str, int, int, int]] = []

    def walk(dir_id: int = 0xF000, prefix: str = "") -> None:
        idx = dir_id & 0x0FFF
        sub_off, first_id, _ = struct.unpack_from("<IHH", rom, fnt_off + idx * 8)
        p = fnt_off + sub_off
        fid = first_id
        while True:
            b = rom[p]
            p += 1
            if b == 0:
                break
            n = b & 0x7F
            name = rom[p : p + n].decode("ascii", "replace")
            p += n
            if b & 0x80:
                (sub_id,) = struct.unpack_from("<H", rom, p)
                p += 2
                walk(sub_id, prefix + name + "/")
            else:
                s, e = struct.unpack_from("<II", rom, fat_off + fid * 8)
                files.append((prefix + name, fid, s, e - s))
                fid += 1

    walk()

    asset_rows = []
    member_rows = []
    total_decomp = 0
    zpr_count = 0

    for path, fid, off, sz in files:
        raw = rom[off : off + sz]
        top_dir = path.split("/")[0] if "/" in path else "<root>"
        base = path.rsplit("/", 1)[-1]
        ext = ("." + base.rsplit(".", 1)[1].lower()) if "." in base else "<none>"
        sha = hashlib.sha256(raw).hexdigest()[:16]
        is_zpr = 1 if (len(raw) > 16 and raw[:4] == b"ZPR\x00") else 0
        raw_magic = "ZPR" if is_zpr else magic_tag(raw)
        decomp_sz = sz
        payload = raw
        if is_zpr:
            zpr_count += 1
            hdr_dsz = struct.unpack_from("<I", raw, 8)[0]
            if 0 < hdr_dsz <= 32 * 1024 * 1024:
                decomp_sz = hdr_dsz
            # Fast header peek first; full decompress only for archive containers (NARC/ZARC/SDAT)
            peek = decompress_zpr(raw, max_out=32)
            inner_fmt = magic_tag(peek) if peek else "RAW"
            if inner_fmt in ("NARC", "ZARC", "SDAT") or ext in (".narc", ".zarc", ".sdat"):
                dec = decompress_zpr(raw)
                if dec is not None:
                    payload = dec
                    decomp_sz = len(dec)
                    inner_fmt = magic_tag(payload)
        else:
            inner_fmt = magic_tag(payload)
        if inner_fmt == "RAW":
            inner_fmt = ext.lstrip(".").upper() if ext != "<none>" else "RAW"

        members: list[tuple[str, str, int]] = []
        if inner_fmt == "NARC":
            members = unpack_narc_members(payload)
        elif inner_fmt == "ZARC":
            members = unpack_zarc_members(payload)
        elif inner_fmt == "SDAT":
            members = unpack_sdat_members(payload)

        cat = classify_asset_category(path, ext, inner_fmt)
        t_fmt = MIGRATION_CATEGORIES[cat]["target_formats"]
        hit_cnt = e2e_hits.get(path.lower(), 0)
        total_decomp += decomp_sz

        asset_rows.append(
            (path, fid, top_dir, ext, sz, decomp_sz, is_zpr, raw_magic, inner_fmt, cat, t_fmt, sha, len(members), hit_cnt)
        )
        for mname, mfmt, msz in members:
            member_rows.append((path, mname, mfmt, msz))

    for cid, meta in MIGRATION_CATEGORIES.items():
        conn.execute(
            "INSERT INTO categories VALUES (?,?,?,?,?,?)",
            (
                cid,
                meta["label"],
                meta["target_formats"],
                meta["modding_unlock"],
                ",".join(meta["e2e_stages"]),
                ",".join(meta["gamestates"]),
            ),
        )
    conn.executemany("INSERT INTO assets VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)", asset_rows)
    conn.executemany("INSERT INTO asset_members VALUES (?,?,?,?)", member_rows)
    conn.commit()
    return {
        "assets": len(asset_rows),
        "inner_members": len(member_rows),
        "zpr_compressed": zpr_count,
        "rom_asset_bytes": sum(r[4] for r in asset_rows),
        "decomp_asset_bytes": total_decomp,
    }


def write_reports(conn: sqlite3.Connection, out_dir: Path, code_stats: dict, asset_stats: dict) -> None:
    cur = conn.cursor()

    # 1. summary.md
    lines = [
        "# PSZ Baseline Code + Asset Knowledge Graph Summary",
        "",
        "Clean-room structural baseline linking all decompiled code (`src/`, `src-readable/`, `port/shim/`) and all retail NitroFS assets (`NTR-C24E-USA`). Zero retail bytes or text included.",
        "",
        "## Overview",
        f"- **Indexed Functions:** `{code_stats['functions']:,}` (`{code_stats['readable']:,}` readable twins, `{code_stats['shimmed']:,}` port shims, `{code_stats['stubs']:,}` remaining stubs)",
        f"- **Static Graph Edges:** `{code_stats['call_edges']:,}` `CALLS`, `{code_stats['data_refs']:,}` `REFS_DATA`",
        f"- **Retail NitroFS Files:** `{asset_stats['assets']:,}` (`{asset_stats['rom_asset_bytes']/(1024*1024):.2f} MiB` on card, `{asset_stats['decomp_asset_bytes']/(1024*1024):.2f} MiB` ZPR-decompressed, `{asset_stats['zpr_compressed']:,}` ZPR-compressed)",
        f"- **Unpacked Inner Archive Members (`NARC` / `ZARC` / `SDAT`):** `{asset_stats['inner_members']:,}`",
        "",
        "## Open-Format Migration Matrix",
        "",
        "| Category | Files | Inner Members | Card MiB | Decomp MiB | Target Open Format | E2E Coverage |",
        "|---|---:|---:|---:|---:|---|---|",
    ]
    cat_rows = cur.execute(
        """
        SELECT c.id, c.label, COUNT(a.path), COALESCE(SUM(a.inner_count),0),
               COALESCE(SUM(a.size_bytes),0), COALESCE(SUM(a.decomp_bytes),0),
               c.target_formats, c.e2e_stages,
               SUM(CASE WHEN a.e2e_hits > 0 THEN 1 ELSE 0 END)
        FROM categories c
        LEFT JOIN assets a ON a.category = c.id
        GROUP BY c.id
        ORDER BY SUM(a.size_bytes) DESC
        """
    ).fetchall()
    for cid, label, fcnt, mcnt, sz, dsz, tfmt, stages, hits in cat_rows:
        hit_str = f"{stages}" + (f" ({hits}/{fcnt} runtime-hit)" if hits else "")
        lines.append(
            f"| `{cid}` | {fcnt:,} | {mcnt:,} | {sz/(1024*1024):.2f} | {dsz/(1024*1024):.2f} | {tfmt} | {hit_str} |"
        )

    lines.extend(["", "## Inner Container Member Breakdown (`NARC` / `ZARC` / `SDAT`)", "", "| Member Format | Count | Unpacked MiB |", "|---|---:|---:|"])
    for mfmt, cnt, msz in cur.execute(
        "SELECT member_format, COUNT(*), SUM(size_bytes) FROM asset_members GROUP BY member_format ORDER BY COUNT(*) DESC LIMIT 25"
    ):
        lines.append(f"| `{mfmt}` | {cnt:,} | {msz/(1024*1024):.2f} |")

    lines.extend(["", "## Code Distribution by Subsystem", "", "| Subsystem | Functions | Matched | Shimmed | Stubbed |", "|---|---:|---:|---:|---:|"])
    for sub, tot, mat, shm, stb in cur.execute(
        """
        SELECT subsystem, COUNT(*),
               SUM(CASE WHEN status LIKE 'matched%' THEN 1 ELSE 0 END),
               SUM(CASE WHEN status = 'shimmed' THEN 1 ELSE 0 END),
               SUM(CASE WHEN status = 'stubbed' THEN 1 ELSE 0 END)
        FROM functions GROUP BY subsystem ORDER BY COUNT(*) DESC
        """
    ):
        lines.append(f"| `{sub}` | {tot:,} | {mat:,} | {shm:,} | {stb:,} |")

    (out_dir / "summary.md").write_text("\n".join(lines) + "\n", encoding="utf-8")

    # 2. migration_matrix.md
    mlines = [
        "# Open-Format Migration & Modding Scope Matrix",
        "",
        "Use `python3 tools/kg/cli.py impact <category|dir|format|FUN_*>` to inspect exact blast radius before refactoring.",
        "",
    ]
    for cid, label, fcnt, mcnt, sz, dsz, tfmt, stages, hits in cat_rows:
        meta = MIGRATION_CATEGORIES[cid]
        fn_cnt = cur.execute("SELECT COUNT(*) FROM functions WHERE subsystem = ?", (cid,)).fetchone()[0]
        loaders = [r[0] for r in cur.execute("SELECT DISTINCT func_name FROM loader_links WHERE category = ? LIMIT 8", (cid,))]
        mlines.extend(
            [
                f"## `{cid}` — {label}",
                f"- **Assets:** `{fcnt:,}` NitroFS files (`{mcnt:,}` inner members), `{sz/(1024*1024):.2f} MiB` card / `{dsz/(1024*1024):.2f} MiB` decompressed",
                f"- **Code Footprint:** `{fn_cnt:,}` tagged functions; key loaders: `{', '.join(loaders) if loaders else 'n/a'}`",
                f"- **Target Open Format:** {tfmt}",
                f"- **Modding / Community Unlock:** {meta['modding_unlock']}",
                f"- **GameStates:** {', '.join(meta['gamestates'])}",
                f"- **Existing E2E Stages:** `{stages}`",
                "",
            ]
        )
    (out_dir / "migration_matrix.md").write_text("\n".join(mlines) + "\n", encoding="utf-8")


def main() -> int:
    ap = argparse.ArgumentParser(description="Build PSZ Baseline Code + Asset Knowledge Graph")
    ap.add_argument("--rom", type=Path, default=REPO_ROOT.parent / "psz-decomp" / "assets" / "psz-us.nds")
    ap.add_argument("--out", type=Path, default=REPO_ROOT / "port/build/kg")
    ap.add_argument("--e2e-logs", type=Path, default=None, help="Optional /tmp/psz-e2e-* dir to record dynamic [FS/NDS] asset hits")
    args = ap.parse_args()

    if not args.rom.is_file():
        print(f"ERROR: ROM not found: {args.rom}", file=sys.stderr)
        return 2
    args.out.mkdir(parents=True, exist_ok=True)
    db_path = args.out / "psz_kg.sqlite"

    t0 = time.monotonic()
    conn = init_db(db_path)
    print("[kg] Indexing code graph (src/, src-readable/, port/shim/, auto_stubs.c)...")
    code_stats = index_code(conn)
    print(f"[kg] Code indexed: {code_stats}")

    e2e_hits = collect_e2e_open_hits(args.e2e_logs)
    if e2e_hits:
        print(f"[kg] Loaded {len(e2e_hits)} unique runtime-opened ROM paths from {args.e2e_logs}")

    print(f"[kg] Scanning & unpacking all NitroFS assets from {args.rom}...")
    asset_stats = index_rom_assets(conn, args.rom, e2e_hits)
    print(f"[kg] Assets indexed: {asset_stats}")

    write_reports(conn, args.out, code_stats, asset_stats)
    conn.close()
    print(f"[kg] Done in {time.monotonic() - t0:.1f}s -> {db_path}")
    print(f"[kg] Reports: {args.out / 'summary.md'} and {args.out / 'migration_matrix.md'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
