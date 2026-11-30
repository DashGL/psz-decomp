#!/usr/bin/env python3
"""Package a self-contained RecompLauncher-compatible macOS arm64 release archive.

Output: port/dist/psz-decomp-macOS-arm64.zip containing:
  - psz-mac                (arm64 Mach-O, rpath rewritten to @executable_path)
  - libSDL2-2.0.0.dylib    (bundled SDL2 shim)
  - libSDL3.dylib          (bundled SDL3 runtime dlopen'd by sdl2-compat)
  - recomplauncher.json    (RecompLauncher manifest + verified USA ROM hashes)
  - README.txt             (controls & usage)

Zero copyrighted ROM bytes or BIOS files are included; users supply their own
Phantasy Star 0 (USA).nds dump (placed next to psz-mac or via RecompLauncher).
"""
import os
import shutil
import stat
import subprocess
import sys
import zipfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
BUILD_BIN = REPO / "port" / "build" / "psz-mac"
MANIFEST = REPO / "port" / "recomplauncher.json"
DIST_DIR = REPO / "port" / "dist"
STAGE_DIR = DIST_DIR / "macOS-arm64"
OUT_ZIP = DIST_DIR / "psz-decomp-macOS-arm64.zip"

README_TEXT = """Phantasy Star Zero — Native Apple Silicon (macOS arm64) Port
===========================================================

Setup
-----
Place your legally dumped retail ROM named:
  Phantasy Star 0 (USA).nds   (or psz-us.nds)
in the same folder as `psz-mac` (or launch via RecompLauncher, which verifies
and places the ROM automatically). Zero Nintendo DS BIOS files are needed.

Run from Terminal
-----------------
  ./psz-mac --rom "Phantasy Star 0 (USA).nds"

Optional flags:
  --layout vertical      Vertical dual-screen stack (default, 512x768)
  --layout horizontal    Side-by-side dual-screen layout (1024x384)

Controls
--------
  D-Pad           Arrow Keys / Gamepad D-Pad or Left Stick
  A               Z / Gamepad East  (Nintendo A / Xbox B / PlayStation Circle)
  B               X / Gamepad South (Nintendo B / Xbox A / PlayStation Cross)
  Y               A / Gamepad West  (Nintendo Y / Xbox X / PlayStation Square)
  X               S / Gamepad North (Nintendo X / Xbox Y / PlayStation Triangle)
  L / R           Q / W / Gamepad Left & Right Shoulders
  Start / Select  Enter / Right Shift / Gamepad Start & Back
  Touchscreen     Left Mouse Click & Drag on the Bottom Screen
  Layout Toggle   F2 (switches between Vertical and Side-by-Side live)
  Quit            Esc / Cmd+Q
"""


def run(cmd):
    subprocess.run(cmd, check=True)


def find_brew_prefix():
    p = subprocess.run(["brew", "--prefix"], capture_output=True, text=True)
    if p.returncode == 0 and p.stdout.strip():
        return Path(p.stdout.strip())
    return Path("/opt/homebrew")


def main():
    if not BUILD_BIN.is_file():
        print(f"[ERROR] {BUILD_BIN} not found; run python3 tools/port/build_mac.py first.", file=sys.stderr)
        sys.exit(1)

    brew = find_brew_prefix()
    sdl2_src = brew / "opt" / "sdl2-compat" / "lib" / "libSDL2-2.0.0.dylib"
    sdl3_src = brew / "opt" / "sdl3" / "lib" / "libSDL3.0.dylib"
    if not sdl2_src.is_file():
        sdl2_src = brew / "lib" / "libSDL2-2.0.0.dylib"

    saved_sav = None
    sav_path = STAGE_DIR / "psz_save.sav"
    if sav_path.is_file():
        saved_sav = sav_path.read_bytes()

    if STAGE_DIR.exists():
        shutil.rmtree(STAGE_DIR)
    STAGE_DIR.mkdir(parents=True, exist_ok=True)

    dst_bin = STAGE_DIR / "psz-mac"
    shutil.copy2(BUILD_BIN, dst_bin)
    os.chmod(dst_bin, dst_bin.stat().st_mode | stat.S_IWUSR | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)

    bundled_libs = []
    if sdl2_src.is_file():
        dst_sdl2 = STAGE_DIR / "libSDL2-2.0.0.dylib"
        shutil.copy2(sdl2_src, dst_sdl2)
        os.chmod(dst_sdl2, 0o755)
        bundled_libs.append(dst_sdl2)
        # Inspect exact install name currently recorded in psz-mac
        ot = subprocess.run(["otool", "-L", str(dst_bin)], capture_output=True, text=True, check=True).stdout
        for line in ot.splitlines():
            line = line.strip()
            if "libSDL2" in line:
                old_ref = line.split(" ", 1)[0]
                run(["install_name_tool", "-change", old_ref, "@executable_path/libSDL2-2.0.0.dylib", str(dst_bin)])
        run(["install_name_tool", "-id", "@executable_path/libSDL2-2.0.0.dylib", str(dst_sdl2)])
        lc = subprocess.run(["otool", "-l", str(dst_bin)], capture_output=True, text=True, check=True).stdout
        if "path @executable_path " not in lc:
            run(["install_name_tool", "-add_rpath", "@executable_path", str(dst_bin)])

    if sdl3_src.is_file():
        # sdl2-compat dlopens @loader_path/libSDL3.dylib and @executable_path/libSDL3.dylib (no .0 suffix)
        dst_sdl3 = STAGE_DIR / "libSDL3.dylib"
        shutil.copy2(sdl3_src, dst_sdl3)
        os.chmod(dst_sdl3, 0o755)
        bundled_libs.append(dst_sdl3)
        run(["install_name_tool", "-id", "@executable_path/libSDL3.dylib", str(dst_sdl3)])

    # Ad-hoc codesign modified arm64 Mach-O binaries (required on Apple Silicon macOS)
    for target in bundled_libs + [dst_bin]:
        run(["codesign", "--force", "--sign", "-", str(target)])

    shutil.copy2(MANIFEST, STAGE_DIR / "recomplauncher.json")
    (STAGE_DIR / "README.txt").write_text(README_TEXT, encoding="utf-8")

    if OUT_ZIP.exists():
        OUT_ZIP.unlink()
    with zipfile.ZipFile(OUT_ZIP, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        for p in sorted(STAGE_DIR.iterdir()):
            zf.write(p, arcname=p.name)

    print(f"[OK] Packaged portable macOS arm64 release -> {OUT_ZIP} ({OUT_ZIP.stat().st_size / (1024*1024):.2f} MiB)")
    print("Contents:")
    for p in sorted(STAGE_DIR.iterdir()):
        print(f"  {p.name:28s} {p.stat().st_size / (1024*1024):6.2f} MiB")

    if saved_sav is not None:
        sav_path.write_bytes(saved_sav)
        print(f"[OK] Preserved local {sav_path.name} (excluded from zip)")


if __name__ == "__main__":
    main()
