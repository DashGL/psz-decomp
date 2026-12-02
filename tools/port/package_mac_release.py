#!/usr/bin/env python3
"""Package a self-contained RecompLauncher-compatible macOS arm64 release archive.

Output: port/dist/psz-decomp-v<version>-macos-arm64.zip containing:
  - Phantasy Star Zero.app/
      Contents/Info.plist
      Contents/MacOS/psz-mac                (arm64 Mach-O, @executable_path rpath)
      Contents/MacOS/libSDL2-2.0.0.dylib    (bundled SDL2 shim)
      Contents/MacOS/libSDL3.dylib          (bundled SDL3 runtime dlopen'd by sdl2-compat)
  - recomplauncher.json                     (RecompLauncher format-1 manifest)
  - README.txt                              (first-boot setup & controls)

Zero copyrighted ROM bytes or BIOS files are included; players supply their own
legally obtained Phantasy Star 0 (USA).nds dump on first boot or via RecompLauncher.
"""
import argparse
import os
import shutil
import stat
import subprocess
import sys
import zipfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
BUILD_BIN = REPO / "port" / "build" / "psz-mac"
MANIFEST = REPO / "recomplauncher.json"
DIST_DIR = REPO / "port" / "dist"
STAGE_DIR = DIST_DIR / "macos-arm64"
APP_NAME = "Phantasy Star Zero.app"

README_TEXT = """Phantasy Star Zero — Native Apple Silicon (macOS arm64) Port
===========================================================

Quick Start (Bring Your Own Legal ROM)
--------------------------------------
1. Double-click "Phantasy Star Zero.app" (or install via RecompLauncher).
   Note: This build is ad-hoc signed (not notarized with an Apple Developer ID).
   If macOS Gatekeeper blocks the first launch with an "unidentified developer"
   warning, right-click "Phantasy Star Zero.app" -> Open, or run in Terminal:
     xattr -dr com.apple.quarantine "Phantasy Star Zero.app"
2. On first launch, select your legally obtained retail dump of:
     Phantasy Star 0 (USA).nds   (Nintendo DS game code: C24E, CRC32: affb07cf)
   The app verifies the ROM and saves a copy in your app data folder so every
   future launch boots straight into the game. Zero DS BIOS files are needed.

Where Your Data Is Stored
-------------------------
  Standalone:      ~/Library/Application Support/DashGL/PhantasyStarZero/
  RecompLauncher:  {install}/recompdata/  (via RECOMPLAUNCHER_DATA)
    - saves/psz_save.sav   (game saves)
    - settings.ini         (layout & fullscreen preferences)
    - logs/psz.log         (diagnostic log)

Run from Terminal (Optional)
----------------------------
  "./Phantasy Star Zero.app/Contents/MacOS/psz-mac" --rom "Phantasy Star 0 (USA).nds"

Optional flags:
  --rom <path> / --game <path>   Explicit path to Phantasy Star 0 (USA).nds
  --data <dir>                   Override data directory (saves, settings, logs)
  --layout vertical|horizontal   Dual-screen layout (default: vertical)
  --scale <1..4>                 Internal 3D resolution scale: 1x..4x (default: 2)
  --fullscreen / --windowed      Start in fullscreen or windowed mode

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
  3D Resolution   F6 or F3 (cycles 1x Native / 2x HD / 3x Full HD / 4x Ultra)
  Layout Toggle   F2 (switches between Vertical and Side-by-Side live)
  Fullscreen      F11 / Cmd+F
  Quit            Cmd+Q
"""


def make_info_plist(version: str) -> str:
    return f"""<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleDevelopmentRegion</key>
    <string>en</string>
    <key>CFBundleDisplayName</key>
    <string>Phantasy Star Zero</string>
    <key>CFBundleExecutable</key>
    <string>psz-mac</string>
    <key>CFBundleIconFile</key>
    <string>AppIcon</string>
    <key>CFBundleIdentifier</key>
    <string>com.dashgl.psz-decomp</string>
    <key>CFBundleInfoDictionaryVersion</key>
    <string>6.0</string>
    <key>CFBundleName</key>
    <string>Phantasy Star Zero</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>{version}</string>
    <key>CFBundleVersion</key>
    <string>{version}</string>
    <key>LSMinimumSystemVersion</key>
    <string>13.0</string>
    <key>NSHighResolutionCapable</key>
    <true/>
</dict>
</plist>
"""


def run(cmd):
    subprocess.run(cmd, check=True)


def find_brew_prefix():
    p = subprocess.run(["brew", "--prefix"], capture_output=True, text=True)
    if p.returncode == 0 and p.stdout.strip():
        return Path(p.stdout.strip())
    return Path("/opt/homebrew")


def verify_portable_deps(binary: Path):
    ot = subprocess.run(["otool", "-L", str(binary)], capture_output=True, text=True, check=True).stdout
    bad = []
    for line in ot.splitlines()[1:]:
        dep = line.strip().split(" ", 1)[0]
        if dep.startswith(("/opt/homebrew", "/usr/local")):
            bad.append(dep)
    if bad:
        raise RuntimeError(f"{binary.name} still references non-portable libraries: {bad}")


def main():
    ap = argparse.ArgumentParser(description="Package portable macOS arm64 .app release for RecompLauncher")
    ap.add_argument("--version", default="0.1.0", help="Release version string (default: 0.1.0)")
    ap.add_argument("--sdl2-lib", default=None, help="Explicit path to libSDL2-2.0.0.dylib (avoids bundling sdl2-compat/SDL3)")
    args = ap.parse_args()
    version = args.version.lstrip("v")

    if not BUILD_BIN.is_file():
        print(f"[ERROR] {BUILD_BIN} not found; run python3 tools/port/build_mac.py first.", file=sys.stderr)
        sys.exit(1)

    brew = find_brew_prefix()
    if args.sdl2_lib:
        sdl2_src = Path(args.sdl2_lib).resolve()
        sdl3_src = Path("/nonexistent")
    else:
        sdl2_src = brew / "opt" / "sdl2-compat" / "lib" / "libSDL2-2.0.0.dylib"
        sdl3_src = brew / "opt" / "sdl3" / "lib" / "libSDL3.0.dylib"
        if not sdl2_src.is_file():
            sdl2_src = brew / "lib" / "libSDL2-2.0.0.dylib"
        if not sdl3_src.is_file():
            sdl3_src = brew / "lib" / "libSDL3.dylib"
        # Only bundle libSDL3.dylib if libSDL2 is actually sdl2-compat (which dlopens SDL3)
        if sdl2_src.is_file() and b"libSDL3" not in sdl2_src.read_bytes():
            sdl3_src = Path("/nonexistent")

    if STAGE_DIR.exists():
        shutil.rmtree(STAGE_DIR)
    app_dir = STAGE_DIR / APP_NAME
    contents_dir = app_dir / "Contents"
    macos_dir = contents_dir / "MacOS"
    resources_dir = contents_dir / "Resources"
    macos_dir.mkdir(parents=True, exist_ok=True)
    resources_dir.mkdir(parents=True, exist_ok=True)

    (contents_dir / "Info.plist").write_text(make_info_plist(version), encoding="utf-8")
    icon_src = REPO / "port" / "host_mac" / "psz_icon.icns"
    if icon_src.is_file():
        shutil.copy2(icon_src, resources_dir / "AppIcon.icns")

    dst_bin = macos_dir / "psz-mac"
    shutil.copy2(BUILD_BIN, dst_bin)
    os.chmod(dst_bin, dst_bin.stat().st_mode | stat.S_IWUSR | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)

    bundled_libs = []
    if sdl2_src.is_file():
        dst_sdl2 = macos_dir / "libSDL2-2.0.0.dylib"
        shutil.copy2(sdl2_src, dst_sdl2)
        os.chmod(dst_sdl2, 0o755)
        bundled_libs.append(dst_sdl2)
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
        # sdl2-compat dlopens @loader_path/libSDL3.dylib and @executable_path/libSDL3.dylib
        dst_sdl3 = macos_dir / "libSDL3.dylib"
        shutil.copy2(sdl3_src, dst_sdl3)
        os.chmod(dst_sdl3, 0o755)
        bundled_libs.append(dst_sdl3)
        run(["install_name_tool", "-id", "@executable_path/libSDL3.dylib", str(dst_sdl3)])

    for target in bundled_libs + [dst_bin]:
        verify_portable_deps(target)
        run(["codesign", "--force", "--sign", "-", str(target)])
    run(["codesign", "--force", "--sign", "-", str(app_dir)])
    run(["codesign", "--verify", "--deep", "--strict", str(app_dir)])

    shutil.copy2(MANIFEST, STAGE_DIR / "recomplauncher.json")
    (STAGE_DIR / "README.txt").write_text(README_TEXT, encoding="utf-8")

    out_zip = DIST_DIR / f"psz-decomp-v{version}-macos-arm64.zip"
    if out_zip.exists():
        out_zip.unlink()
    with zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        for p in sorted(STAGE_DIR.rglob("*")):
            if p.is_file():
                rel = p.relative_to(STAGE_DIR).as_posix()
                zf.write(p, arcname=rel)

    print(f"[OK] Packaged portable macOS arm64 release -> {out_zip} ({out_zip.stat().st_size / (1024*1024):.2f} MiB)")
    print("Archive contents:")
    for p in sorted(STAGE_DIR.rglob("*")):
        if p.is_file():
            rel = p.relative_to(STAGE_DIR).as_posix()
            print(f"  {rel:56s} {p.stat().st_size / (1024*1024):6.2f} MiB")


if __name__ == "__main__":
    main()
