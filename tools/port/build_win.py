#!/usr/bin/env python3
"""Build and package a portable Windows x64 release of Phantasy Star Zero.

Intended to run on Windows (e.g., GitHub Actions windows-latest with MSYS2 UCRT64
clang + SDL2 + wabt wasm2c runtime headers). Reuses the pre-generated w2c C files
under port/build/w2c/ (or generates them via build_mac.py --w2c-only).

Output:
  - port/build/psz-win.exe
  - port/dist/psz-decomp-v<version>-windows-x64.zip containing:
      psz-win.exe, SDL2.dll (and any MinGW runtime DLLs), recomplauncher.json, README.txt
"""
import argparse
import concurrent.futures
import os
import pathlib
import shutil
import struct
import subprocess
import sys
import time
import zipfile

REPO = pathlib.Path(__file__).resolve().parents[2]
W2C_DIR = REPO / "port" / "build" / "w2c"
WIN_OBJ_DIR = REPO / "port" / "build" / "win_obj"
BUILD_EXE = REPO / "port" / "build" / "psz-win.exe"
DIST_DIR = REPO / "port" / "dist"
STAGE_DIR = DIST_DIR / "windows-x64"
MANIFEST = REPO / "recomplauncher.json"

README_TEXT = """Phantasy Star Zero — Native Windows (x64) Port
==============================================

Quick Start (Bring Your Own Legal ROM)
--------------------------------------
1. Double-click "psz-win.exe" (or install via RecompLauncher).
2. On first launch, select your legally obtained retail dump of:
     Phantasy Star 0 (USA).nds   (Nintendo DS game code: C24E)
   The app verifies the ROM and saves a copy in your user data folder so every
   future launch boots straight into the game. Zero DS BIOS files are needed.

Where Your Data Is Stored
-------------------------
  Standalone:      %LOCALAPPDATA%\\DashGL\\PhantasyStarZero\\
  RecompLauncher:  {install}\\recompdata\\  (via RECOMPLAUNCHER_DATA)
    - saves\\psz_save.sav   (game saves)
    - settings.ini         (layout & fullscreen preferences)
    - logs\\psz.log         (diagnostic log)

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
  3D Resolution   F6 or F3 (cycles 1x Native / 2x HD / 3x Full HD / 4x Ultra)
  Graphics API    F1 Setup Menu or --renderer auto|d3d11|d3d12|vulkan|opengl|software
  Fullscreen      F11 / Alt+Enter
"""


def find_wabt_rt(wabt_dir_arg):
    cands = []
    if wabt_dir_arg:
        p = pathlib.Path(wabt_dir_arg)
        cands += [p / "share" / "wabt" / "wasm2c", p / "wasm2c", p]
    if os.environ.get("WABT_RT_DIR"):
        cands.append(pathlib.Path(os.environ["WABT_RT_DIR"]))
    for base in ("C:/msys64/ucrt64", "C:/msys64/mingw64"):
        cands.append(pathlib.Path(base) / "share" / "wabt" / "wasm2c")
    for c in cands:
        if (c / "wasm-rt-impl.c").is_file():
            return c
    raise FileNotFoundError(f"Could not find wasm-rt-impl.c in {cands}; pass --wabt-rt-dir")


def verify_pe_image(exe_path: pathlib.Path, stage_dir: pathlib.Path) -> None:
    """Parse PE32+ header + import table (pure Python) and check stack reserve & DLLs."""
    data = exe_path.read_bytes()
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe:pe + 4] != b"PE\0\0":
        raise RuntimeError(f"{exe_path}: not a PE image")
    num_sec = struct.unpack_from("<H", data, pe + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe + 20)[0]
    opt = pe + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    if magic != 0x20B:
        raise RuntimeError(f"{exe_path}: expected PE32+ (0x20b), got 0x{magic:x}")
    subsystem = struct.unpack_from("<H", data, opt + 68)[0]
    stack_reserve = struct.unpack_from("<Q", data, opt + 72)[0]
    stack_commit = struct.unpack_from("<Q", data, opt + 80)[0]
    imp_rva, _imp_sz = struct.unpack_from("<II", data, opt + 120)

    sections = []
    sec_off = opt + opt_size
    for i in range(num_sec):
        off = sec_off + i * 40
        vsize, va, rsize, rptr = struct.unpack_from("<IIII", data, off + 8)
        sections.append((va, max(vsize, rsize), rptr))

    def rva_to_off(rva: int) -> int:
        for va, span, rptr in sections:
            if va <= rva < va + span:
                return rptr + (rva - va)
        raise RuntimeError(f"RVA 0x{rva:x} outside PE sections")

    dlls = []
    if imp_rva:
        cur = rva_to_off(imp_rva)
        while cur + 20 <= len(data):
            orig_thunk, _ts, _fwd, name_rva, first_thunk = struct.unpack_from("<IIIII", data, cur)
            if orig_thunk == 0 and name_rva == 0 and first_thunk == 0:
                break
            if name_rva:
                noff = rva_to_off(name_rva)
                end = data.index(b"\0", noff)
                dlls.append(data[noff:end].decode("ascii", errors="replace"))
            cur += 20

    print(f"[PE] {exe_path.name}: Subsystem={subsystem}, StackReserve={stack_reserve} ({stack_reserve // (1024*1024)} MiB), StackCommit={stack_commit}")
    print(f"[PE] Imported DLLs ({len(dlls)}): {', '.join(dlls)}")
    if stack_reserve < 8 * 1024 * 1024:
        raise RuntimeError(f"StackReserve {stack_reserve} < 8 MiB!")

    staged = {p.name.lower() for p in stage_dir.iterdir() if p.is_file()}
    win_sys = {
        "kernel32.dll", "user32.dll", "gdi32.dll", "comdlg32.dll", "shell32.dll",
        "winhttp.dll", "advapi32.dll", "ole32.dll", "msvcrt.dll", "ws2_32.dll",
        "ucrtbase.dll", "ntdll.dll", "winmm.dll", "imm32.dll", "version.dll",
        "setupapi.dll", "cfgmgr32.dll", "oleaut32.dll", "shlwapi.dll",
    }
    missing = [
        d for d in dlls
        if d.lower() not in staged
        and d.lower() not in win_sys
        and not d.lower().startswith("api-ms-win-")
    ]
    if missing:
        raise RuntimeError(f"Unbundled non-system DLLs imported by {exe_path.name}: {missing}")


def main():
    ap = argparse.ArgumentParser(description="Build & package native Windows x64 psz-win.exe")
    ap.add_argument("--version", default="0.1.0", help="Release version (default: 0.1.0)")
    ap.add_argument("--wabt-rt-dir", default=None, help="Directory containing wasm-rt.h & wasm-rt-impl.c")
    ap.add_argument("--cc", default=os.environ.get("CC", "clang"), help="C compiler (default: clang)")
    ap.add_argument("--workers", type=int, default=max(1, min(10, os.cpu_count() or 8)))
    args = ap.parse_args()
    version = args.version.lstrip("v")

    if not (W2C_DIR / "psz_game_0.c").is_file():
        print("[INFO] port/build/w2c/ missing; running build_mac.py --w2c-only...")
        subprocess.run([sys.executable, str(REPO / "tools/port/build_mac.py"), "--w2c-only"], check=True)

    wabt_rt = find_wabt_rt(args.wabt_rt_dir)
    wabt_inc = wabt_rt if (wabt_rt / "wasm-rt.h").is_file() else wabt_rt.parents[2] / "include"

    WIN_OBJ_DIR.mkdir(parents=True, exist_ok=True)
    sdl_cflags = subprocess.check_output(["pkg-config", "--cflags", "sdl2"], text=True).split()
    sdl_cflags = [tok for tok in sdl_cflags if tok != "-Dmain=SDL_main"]
    sdl_libs = subprocess.check_output(["pkg-config", "--libs", "sdl2"], text=True).split()
    # Filter out -lSDL2main since host_mac.c defines SDL_MAIN_HANDLED and WinMain calls psz_app_main directly
    sdl_libs = [tok for tok in sdl_libs if tok not in ("-lSDL2main", "-mwindows")]

    rl_ach_dir = REPO / "port" / "third_party" / "rl_achievements"
    rl_ach_srcs = (
        [rl_ach_dir / "src" / "rl_achievements.c", rl_ach_dir / "third_party" / "cjson" / "cJSON.c"]
        + sorted((rl_ach_dir / "third_party" / "rcheevos" / "src" / "runtime").glob("*.c"))
        + sorted((rl_ach_dir / "third_party" / "rcheevos" / "src" / "util").glob("*.c"))
    )
    rl_ach_inc = [
        f"-I{rl_ach_dir / 'include'}",
        f"-I{rl_ach_dir / 'third_party' / 'cjson'}",
        f"-I{rl_ach_dir / 'third_party' / 'rcheevos' / 'include'}",
        f"-I{rl_ach_dir / 'third_party' / 'rcheevos' / 'src'}",
        "-DRC_DISABLE_LUA",
    ]

    c_units = sorted(W2C_DIR.glob("psz_game*.c")) + [
        wabt_rt / "wasm-rt-impl.c",
        wabt_rt / "wasm-rt-mem-impl.c",
        REPO / "port" / "host_mac" / "host_mac.c",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_d3d11.c",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_d3d12.cpp",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_vk.c",
        REPO / "port" / "host_mac" / "gpu" / "psz_gpu_gl.c",
        REPO / "port" / "host_win" / "host_win_dialog.c",
        REPO / "port" / "host_win" / "host_win_ws.c",
    ] + rl_ach_srcs

    def compile_one(cf: pathlib.Path):
        co = WIN_OBJ_DIR / (cf.stem + ".o")
        extra = list(sdl_cflags) if cf.name in ("host_mac.c", "psz_gpu_gl.c") else []
        if cf.name in ("host_mac.c", "host_win_ws.c") or rl_ach_dir in cf.parents:
            extra.extend(rl_ach_inc)
        if cf.name == "wasm-rt-impl.c":
            extra.append("-DWASM_RT_TRAP_HANDLER=psz_trap_handler")
        if cf.suffix == ".cpp":
            extra.extend(["-x", "c++", "-fno-exceptions", "-fno-rtti", "-fno-threadsafe-statics"])
        if cf.name == "host_mac.c" or cf.parent.name == "gpu":
            opt = "-O3"
        elif cf.name.startswith("psz_game"):
            opt = "-O1"
        else:
            opt = "-O2"
        r = subprocess.run([
            args.cc, "-c", opt,
            f"-I{wabt_inc}", f"-I{wabt_rt}", f"-I{W2C_DIR}",
            f"-I{REPO / 'port' / 'host_mac'}",
            "-Wno-unused-variable", "-Wno-unused-function", "-Wno-parentheses-equality",
            *extra, str(cf), "-o", str(co),
        ], capture_output=True, text=True)
        return (cf.name, r.returncode, co, r.stderr.strip()[-1200:])

    t0 = time.time()
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as ex:
        res = list(ex.map(compile_one, c_units))
    fails = [(n, err) for n, rc, _, err in res if rc != 0]
    if fails:
        for n, err in fails:
            print(f"[ERROR] win compile {n}:\n{err}", file=sys.stderr)
        sys.exit(1)
    print(f"[OK] Compiled {len(res)} Windows x64 units in {time.time() - t0:.1f}s")

    objs = [str(co) for _, _, co, _ in res]
    BUILD_EXE.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([
        args.cc, "-O2", "-mwindows",
        "-Wl,--stack,8388608",
        *objs, *sdl_libs,
        "-lcomdlg32", "-lshell32", "-luser32", "-lwinhttp", "-lwinmm", "-lm",
        "-o", str(BUILD_EXE),
    ], check=True)
    print(f"[OK] Linked {BUILD_EXE} ({BUILD_EXE.stat().st_size / (1024*1024):.2f} MiB)")

    # Package portable zip with SDL2.dll (and any non-Windows MinGW DLLs) + recomplauncher.json
    if STAGE_DIR.exists():
        shutil.rmtree(STAGE_DIR)
    STAGE_DIR.mkdir(parents=True, exist_ok=True)
    shutil.copy2(BUILD_EXE, STAGE_DIR / "psz-win.exe")

    # Locate and bundle SDL2.dll + any needed MinGW runtime DLLs from compiler bin dir
    cc_bin = pathlib.Path(shutil.which(args.cc) or ".").resolve().parent
    dll_candidates = ["SDL2.dll", "libwinpthread-1.dll", "libgcc_s_seh-1.dll"]
    for dll_name in dll_candidates:
        src_dll = cc_bin / dll_name
        if src_dll.is_file():
            shutil.copy2(src_dll, STAGE_DIR / dll_name)

    shutil.copy2(MANIFEST, STAGE_DIR / "recomplauncher.json")
    (STAGE_DIR / "README.txt").write_text(README_TEXT, encoding="utf-8")
    verify_pe_image(BUILD_EXE, STAGE_DIR)

    out_zip = DIST_DIR / f"psz-decomp-v{version}-windows-x64.zip"
    if out_zip.exists():
        out_zip.unlink()
    with zipfile.ZipFile(out_zip, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        for p in sorted(STAGE_DIR.iterdir()):
            if p.is_file():
                zf.write(p, arcname=p.name)

    print(f"[OK] Packaged Windows x64 release -> {out_zip} ({out_zip.stat().st_size / (1024*1024):.2f} MiB)")
    for p in sorted(STAGE_DIR.iterdir()):
        print(f"  {p.name:28s} {p.stat().st_size / (1024*1024):6.2f} MiB")


if __name__ == "__main__":
    main()
