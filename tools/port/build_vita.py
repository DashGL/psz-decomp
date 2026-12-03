#!/usr/bin/env python3
"""Build a standalone PS Vita (.vpk) package of Phantasy Star Zero (BYO ROM).

Compiles the wasm2c-generated C engine (port/build/w2c/psz_game*.c) + native
PS Vita host (port/host_vita/host_vita.c + wasm_rt_vita.c) with VitaSDK
(arm-vita-eabi-gcc), generates clean-room 8-bit indexed LiveArea assets, and
packages a safe homebrew VPK (compatible with real PS Vita & Vita3K Android).

Output: port/dist/psz-decomp-v<version>-vita.vpk
"""
import argparse
import concurrent.futures
import os
import pathlib
import struct
import subprocess
import sys
import time
import zipfile
import zlib

REPO = pathlib.Path(__file__).resolve().parents[2]
W2C_DIR = REPO / "port" / "build" / "w2c"
VITA_BUILD = REPO / "port" / "build" / "vita"
VITA_OBJ = VITA_BUILD / "obj"
VITA_SYS = VITA_BUILD / "sce_sys"
HOST_VITA = REPO / "port" / "host_vita"
DIST_DIR = REPO / "port" / "dist"


def find_vitasdk(arg_path):
    cands = []
    if arg_path:
        cands.append(pathlib.Path(arg_path))
    if os.environ.get("VITASDK"):
        cands.append(pathlib.Path(os.environ["VITASDK"]))
    cands += [
        pathlib.Path.home() / "vitasdk",
        pathlib.Path("/usr/local/vitasdk"),
        pathlib.Path("/opt/vitasdk"),
    ]
    for c in cands:
        if (c / "bin" / "arm-vita-eabi-gcc").is_file():
            return c
    raise FileNotFoundError(f"VitaSDK not found in {cands}; install VitaSDK or pass --vitasdk")


def find_wabt_inc(arg_path):
    cands = []
    if arg_path:
        p = pathlib.Path(arg_path)
        cands += [p, p / "include", p / "share" / "wabt" / "wasm2c"]
    if os.environ.get("WABT_RT_DIR"):
        cands.append(pathlib.Path(os.environ["WABT_RT_DIR"]))
    cands += [
        pathlib.Path("/opt/homebrew/include"),
        pathlib.Path("/usr/local/include"),
        pathlib.Path("/usr/include"),
        pathlib.Path("/usr/share/wabt/wasm2c"),
    ]
    for c in cands:
        if (c / "wasm-rt.h").is_file():
            return c
    raise FileNotFoundError(f"wasm-rt.h not found in {cands}; install wabt or pass --wabt-rt-dir")


def _png_chunk(tag: bytes, data: bytes) -> bytes:
    crc = zlib.crc32(tag + data) & 0xffffffff
    return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", crc)


def write_indexed8_png(path: pathlib.Path, w: int, h: int, palette_rgb, indices: bytes):
    """Write a PS Vita LiveArea-compliant 8-bit indexed PNG (color type 3)."""
    assert len(indices) == w * h
    plte = bytearray()
    for r, g, b in palette_rgb:
        plte += bytes((r & 0xff, g & 0xff, b & 0xff))
    while len(plte) < 3 * 256:
        plte += b"\x00\x00\x00"
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        raw += indices[y * w:(y + 1) * w]
    ihdr = struct.pack(">IIBBBBB", w, h, 8, 3, 0, 0, 0)
    png = (
        b"\x89PNG\r\n\x1a\n"
        + _png_chunk(b"IHDR", ihdr)
        + _png_chunk(b"PLTE", bytes(plte))
        + _png_chunk(b"IDAT", zlib.compress(bytes(raw), 6))
        + _png_chunk(b"IEND", b"")
    )
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


def generate_cleanroom_livearea(sys_dir: pathlib.Path):
    """Generate clean-room 8-bit indexed LiveArea assets (zero copyrighted assets)."""
    # Shared cosmic + icy-blue + amber PSZ-inspired palette (32 colors)
    pal = []
    # 0..15: deep cosmos navy -> bright cyan-blue gradient
    for i in range(16):
        r = int(8 + (i * 42) // 15)
        g = int(14 + (i * 96) // 15)
        b = int(34 + (i * 158) // 15)
        pal.append((r, g, b))
    # 16..23: icy silver-blue panel tones
    for i in range(8):
        r = int(140 + (i * 110) // 7)
        g = int(176 + (i * 74) // 7)
        b = int(214 + (i * 41) // 7)
        pal.append((r, g, b))
    # 24..31: warm amber-gold accents
    for i in range(8):
        r = int(208 + (i * 47) // 7)
        g = int(124 + (i * 96) // 7)
        b = int(18 + (i * 78) // 7)
        pal.append((r, g, b))

    # 1. icon0.png (128x128) — cosmic crescent orb + golden orbital ring
    iw, ih = 128, 128
    ibuf = bytearray(iw * ih)
    for y in range(ih):
        for x in range(iw):
            dx, dy = x - 64, y - 64
            d2 = dx * dx + dy * dy
            c = min(11, (y * 12) // ih)
            if 1850 <= d2 <= 2400:
                c = 28  # golden orbital ring
            elif d2 < 1600:
                # Shadowed moon orb with luminous lower-right crescent
                if (dx + 8) * (dx + 8) + (dy + 8) * (dy + 8) > 1250:
                    c = 22
                else:
                    c = 4
            elif ((x * 37 + y * 91) ^ (x * 13)) & 127 == 0:
                c = 23
            ibuf[y * iw + x] = c
    write_indexed8_png(sys_dir / "icon0.png", iw, ih, pal, bytes(ibuf))

    # 2. livearea/contents/bg.png (840x500) — cosmic starfield + subtle horizon glow
    bw, bh = 840, 500
    bbuf = bytearray(bw * bh)
    for y in range(bh):
        base = min(14, (y * 15) // bh)
        row_off = y * bw
        for x in range(bw):
            c = base
            if y < 380 and (((x * 131 + y * 257) ^ (x * 17 - y * 31)) & 511) == 0:
                c = 22
            bbuf[row_off + x] = c
    write_indexed8_png(sys_dir / "livearea" / "contents" / "bg.png", bw, bh, pal, bytes(bbuf))

    # 3. livearea/contents/startup.png (280x158) — sleek PSZ icy-blue chamfered start plate
    sw, sh = 280, 158
    sbuf = bytearray(sw * sh)
    for y in range(sh):
        for x in range(sw):
            if y < 6 or y >= sh - 6 or x < 6 or x >= sw - 6:
                c = 26  # amber outer rim
            elif y < 36:
                c = 3   # navy header bar
            elif y < 40:
                c = 28  # gold divider
            else:
                c = 18 if (y & 3) == 0 else 19
            sbuf[y * sw + x] = c
    write_indexed8_png(sys_dir / "livearea" / "contents" / "startup.png", sw, sh, pal, bytes(sbuf))

    # 4. livearea/contents/template.xml
    tpl = (
        '<?xml version="1.0" encoding="utf-8"?>\n'
        '<livearea style="a1" format-ver="01.00" content-rev="1">\n'
        '  <livearea-background>\n'
        '    <image>bg.png</image>\n'
        '  </livearea-background>\n'
        '  <gate>\n'
        '    <startup-image>startup.png</startup-image>\n'
        '  </gate>\n'
        '</livearea>\n'
    )
    (sys_dir / "livearea" / "contents" / "template.xml").write_text(tpl, encoding="utf-8")


def run(cmd, env=None):
    subprocess.run(cmd, check=True, env=env)


def main():
    ap = argparse.ArgumentParser(description="Build PS Vita .vpk for Phantasy Star Zero")
    ap.add_argument("--version", default="0.6.0", help="Release version (default: 0.6.0)")
    ap.add_argument("--vitasdk", default=None, help="Path to VitaSDK root")
    ap.add_argument("--wabt-rt-dir", default=None, help="Directory containing wasm-rt.h")
    ap.add_argument("--title-id", default="PSZD00001", help="9-char PS Vita Title ID (default: PSZD00001)")
    ap.add_argument("--workers", type=int, default=max(1, min(10, os.cpu_count() or 8)))
    ap.add_argument("--host-only", action="store_true", help="Skip recompiling cached psz_game*.o units")
    args = ap.parse_args()
    version = args.version.lstrip("v")

    if not (W2C_DIR / "psz_game_0.c").is_file():
        print("[INFO] port/build/w2c/ missing; running build_mac.py --w2c-only...")
        run([sys.executable, str(REPO / "tools/port/build_mac.py"), "--w2c-only"])

    sdk = find_vitasdk(args.vitasdk)
    wabt_inc = find_wabt_inc(args.wabt_rt_dir)
    sdk_bin = sdk / "bin"
    cc = str(sdk_bin / "arm-vita-eabi-gcc")

    env = os.environ.copy()
    env["VITASDK"] = str(sdk)
    env["PATH"] = f"{sdk_bin}:{env.get('PATH', '')}"

    print(f"[INFO] VitaSDK : {sdk}")
    print(f"[INFO] wabt inc: {wabt_inc}")

    VITA_OBJ.mkdir(parents=True, exist_ok=True)
    DIST_DIR.mkdir(parents=True, exist_ok=True)

    game_units = sorted(W2C_DIR.glob("psz_game*.c"))
    host_units = [HOST_VITA / "wasm_rt_vita.c", HOST_VITA / "host_vita.c"]
    all_units = game_units + host_units

    common_flags = [
        "-mcpu=cortex-a9", "-mfpu=neon", "-mfloat-abi=softfp", "-mthumb",
        "-DWASM_RT_USE_MMAP=0",
        "-DWASM_RT_MEMCHECK_BOUNDS_CHECK=1",
        "-DWASM_RT_USE_STACK_DEPTH_COUNT=0",
        f"-I{wabt_inc}",
        f"-I{W2C_DIR}",
        f"-I{REPO / 'port' / 'host_mac'}",
        "-Wno-unused-variable", "-Wno-unused-function",
    ]

    def compile_one(cf: pathlib.Path):
        co = VITA_OBJ / (cf.stem + ".o")
        is_game = cf.name.startswith("psz_game")
        if args.host_only and is_game and co.is_file() and co.stat().st_mtime >= cf.stat().st_mtime:
            return (cf.name, 0, co, "")
        opt = "-O1" if is_game else "-O2"
        r = subprocess.run(
            [cc, "-c", opt, *common_flags, str(cf), "-o", str(co)],
            capture_output=True, text=True, env=env,
        )
        return (cf.name, r.returncode, co, r.stderr.strip()[-1500:])

    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        res = list(ex.map(compile_one, all_units))
    fails = [(n, err) for n, rc, _, err in res if rc != 0]
    if fails:
        for n, err in fails:
            print(f"[ERROR] vita compile {n}:\n{err}", file=sys.stderr)
        sys.exit(1)
    print(f"[OK] Compiled {len(res)} PS Vita armv7-a units in {time.time() - t0:.1f}s")

    # Link ELF (-Wl,-q required by vita-elf-create for relocations)
    elf_path = VITA_BUILD / "psz_vita.elf"
    velf_path = VITA_BUILD / "psz_vita.velf"
    eboot_path = VITA_BUILD / "eboot.bin"
    sfo_path = VITA_BUILD / "param.sfo"

    objs = [str(co) for _, _, co, _ in res]
    t_link = time.time()
    run([
        cc, "-Wl,-q", "-mcpu=cortex-a9", "-mfpu=neon", "-mfloat-abi=softfp", "-mthumb",
        *objs,
        "-lSceDisplay_stub",
        "-lSceCtrl_stub",
        "-lSceTouch_stub",
        "-lSceAudio_stub",
        "-lScePower_stub",
        "-lSceSysmem_stub",
        "-lSceIofilemgr_stub",
        "-lSceKernelThreadMgr_stub",
        "-lSceLibKernel_stub",
        "-lSceProcessmgr_stub",
        "-lm",
        "-o", str(elf_path),
    ], env=env)
    print(f"[OK] Linked {elf_path.name} ({elf_path.stat().st_size / (1024*1024):.2f} MiB) in {time.time() - t_link:.1f}s")

    run([str(sdk_bin / "vita-elf-create"), str(elf_path), str(velf_path)], env=env)
    run([str(sdk_bin / "vita-make-fself"), "-s", str(velf_path), str(eboot_path)], env=env)
    print(f"[OK] Built safe SELF eboot.bin ({eboot_path.stat().st_size / (1024*1024):.2f} MiB)")

    # ATTRIBUTE2=12 enables PS Vita extended high-memory mode (+100 MiB User RW RAM).
    # ScePromoterUtil strictly requires APP_VER in exact NN.NN format (else error 0x80101104!).
    vparts = [int(p) for p in version.split(".") if p.isdigit()]
    app_ver = f"{vparts[0] if len(vparts) >= 1 else 0:02d}.{vparts[1] if len(vparts) >= 2 else 0:02d}"
    run([
        str(sdk_bin / "vita-mksfoex"),
        "-s", f"TITLE_ID={args.title_id}",
        "-s", f"APP_VER={app_ver}",
        "-d", "ATTRIBUTE2=12",
        "Phantasy Star Zero",
        str(sfo_path),
    ], env=env)

    generate_cleanroom_livearea(VITA_SYS)

    out_vpk = DIST_DIR / f"psz-decomp-v{version}-vita.vpk"
    if out_vpk.exists():
        out_vpk.unlink()
    run([
        str(sdk_bin / "vita-pack-vpk"),
        "-s", str(sfo_path),
        "-b", str(eboot_path),
        "-a", f"{VITA_SYS / 'icon0.png'}=sce_sys/icon0.png",
        "-a", f"{VITA_SYS / 'livearea/contents/bg.png'}=sce_sys/livearea/contents/bg.png",
        "-a", f"{VITA_SYS / 'livearea/contents/startup.png'}=sce_sys/livearea/contents/startup.png",
        "-a", f"{VITA_SYS / 'livearea/contents/template.xml'}=sce_sys/livearea/contents/template.xml",
        str(out_vpk),
    ], env=env)

    with zipfile.ZipFile(out_vpk, "r") as zf:
        names = zf.namelist()
    print(f"\nSUCCESS! Built PS Vita VPK -> {out_vpk} ({out_vpk.stat().st_size / (1024*1024):.2f} MiB)")
    print(f"  Title ID : {args.title_id} (High-Memory Mode ATTRIBUTE2=12)")
    print(f"  Contents : {', '.join(names)}")
    print("  BYO ROM  : Copy Phantasy Star 0 (USA).nds -> ux0:data/psz/psz-us.nds")


if __name__ == "__main__":
    main()
