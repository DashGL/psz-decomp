"""Verifier-backed de-raw-addressing tool for Stage A of the PC port.

Replaces hardcoded DS RAM addresses (0x02000000..0x021fffff) in src/arm9/ and
src/ovNNN/ with relocatable extern symbols (DAT_xxxxxxxx, FUN_xxxxxxxx,
DAT_overlay_N__xxxxxxxx, FUN_overlay_N__xxxxxxxx).

Every single rewritten file is compiled with the pinned mwccarm compiler and
verified byte-for-byte + relocation-for-relocation against the retail ROM before
being written to disk.
"""
import argparse
import concurrent.futures
import json
import os
import pathlib
import re
import sys
import tempfile

REPO = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools"))
import match as M  # noqa: E402

ARM9_BASE = 0x02000000
ARM9_BSS_END = 0x0211E640
ARM9_TEXT_END = 0x020EB900  # upper bound for ARM9 functions (rodata starts ~0x020eb9xx)

TOK_RE = re.compile(
    r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", re.S
)
HEX_ADDR_RE = re.compile(r"\b0x0?(2[0-9a-fA-F]{6})[uUlL]*\b")
DEREF_CAST_RE = re.compile(
    r"\*\s*\(\s*([A-Za-z_][A-Za-z0-9_\s\*]*?)\s*\*\s*\)\s*0x0?(2[0-9a-fA-F]{6})[uUlL]*\b"
)
PTR_CAST_RE = re.compile(
    r"\(\s*([A-Za-z_][A-Za-z0-9_\s\*]*?)\s*\*\s*\)\s*0x0?(2[0-9a-fA-F]{6})[uUlL]*\b"
)
DEFINE_CAST_RE = re.compile(
    r"^(\s*#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)\s+)\(\(\s*([A-Za-z_][A-Za-z0-9_\s\*]*?)\s*\*\s*\)\s*0x0?(2[0-9a-fA-F]{6})[uUlL]*\s*\)\s*$",
    re.M,
)


def load_overlay_ranges():
    """Parse base_address, code_size, bss_size from overlays.yaml without PyYAML."""
    yml = (REPO / "assets/extracted/arm9_overlays/overlays.yaml").read_text(encoding="utf-8")
    ov_ranges = {}
    cur = {}
    for line in yml.splitlines():
        s = line.strip()
        if s.startswith("- id:"):
            if "id" in cur:
                ov_ranges[cur["id"]] = (
                    cur["base_address"],
                    cur["base_address"] + cur["code_size"],
                    cur["base_address"] + cur["code_size"] + cur["bss_size"],
                )
            cur = {"id": int(s.split(":")[1].strip())}
        elif ":" in s and cur:
            k, v = s.split(":", 1)
            k = k.strip()
            if k in ("base_address", "code_size", "bss_size"):
                cur[k] = int(v.strip())
    if "id" in cur:
        ov_ranges[cur["id"]] = (
            cur["base_address"],
            cur["base_address"] + cur["code_size"],
            cur["base_address"] + cur["code_size"] + cur["bss_size"],
        )
    return ov_ranges


def load_func_maps():
    arm9_funcs = {}
    ov_funcs = {}
    pat = re.compile(r"name=(\S+)\s+module=(\S+)\s+addr=0x([0-9a-fA-F]+)")
    for fname in ("symbols.txt", "overlay_symbols.txt"):
        p = REPO / "config/arm9" / fname
        if not p.is_file():
            continue
        for line in p.read_text(encoding="utf-8").splitlines():
            m = pat.match(line.strip())
            if not m:
                continue
            name, mod, addr = m.group(1), m.group(2), int(m.group(3), 16)
            if mod in ("arm9", "main"):
                arm9_funcs[addr] = name
            else:
                m_ov = re.search(r"(\d+)$", mod)
                if m_ov:
                    oid = int(m_ov.group(1))
                    ov_funcs.setdefault(oid, {})[addr] = name
    return arm9_funcs, ov_funcs


def strip_comments_strings(txt: str) -> str:
    return TOK_RE.sub(lambda m: " " * len(m.group(0)), txt)


def classify_addr(val: int, ov_id, ov_ranges, arm9_funcs, ov_funcs, is_ptr_ctx: bool):
    """Return (sym_name, is_func) or (None, False) if not a relocatable address."""
    # Skip 0x02000000 unless explicitly in a pointer cast (it's also 1<<25 bitmask!)
    if val == 0x02000000 and not is_ptr_ctx:
        return None, False
    # ARM9 range
    if ARM9_BASE <= val < ARM9_BSS_END:
        if val in arm9_funcs:
            return arm9_funcs[val], True
        if (val & 1) and (val - 1) in arm9_funcs and val < ARM9_TEXT_END:
            return arm9_funcs[val - 1], True
        return f"DAT_{val:08x}", False
    # Overlay-local range (only when inside that overlay!)
    if ov_id is not None and ov_id in ov_ranges:
        base, code_end, bss_end = ov_ranges[ov_id]
        if base <= val < bss_end:
            of = ov_funcs.get(ov_id, {})
            if val in of:
                return of[val], True
            if (val & 1) and (val - 1) in of and val < code_end:
                return of[val - 1], True
            return f"DAT_overlay_{ov_id}__{val:08x}", False
    return None, False


def insert_decls(src: str, decls: list[str], is_cpp: bool) -> str:
    if not decls:
        return src
    block = "\n".join(decls)
    if is_cpp:
        block = 'extern "C" {\n' + block + "\n}"
    lines = src.splitlines(True)
    ins = 0
    i = 0
    while i < len(lines):
        s = lines[i].strip()
        if s == "" or s.startswith("//") or s.startswith("#include") or s.startswith("#pragma"):
            ins = i + 1
            i += 1
        elif s.startswith("/*"):
            # advance past block comment
            while i < len(lines) and "*/" not in lines[i]:
                i += 1
            ins = i + 1
            i += 1
        else:
            break
    return "".join(lines[:ins]) + block + "\n" + "".join(lines[ins:])


def transform_code_only(txt: str, fn):
    out = []
    pos = 0
    for m in TOK_RE.finditer(txt):
        out.append(fn(txt[pos:m.start()]))
        out.append(m.group(0))
        pos = m.end()
    out.append(fn(txt[pos:]))
    return "".join(out)


def build_candidate(txt: str, ov_id, ov_ranges, arm9_funcs, ov_funcs, strategy: str):
    is_cpp = "//cpp" in txt
    stripped = strip_comments_strings(txt)

    # Check if already declares symbol to avoid duplicate extern conflicts
    existing_syms = set(re.findall(r"\b(?:DAT|FUN)_[A-Za-z0-9_]+\b", stripped))

    # Inspect all occurrences of 0x02xxxxxx
    addr_info = {}  # val -> (sym, is_func)
    for m in HEX_ADDR_RE.finditer(stripped):
        val = int(m.group(1), 16)
        if val in addr_info:
            continue
        # Check if preceded by a cast ')'
        before = stripped[max(0, m.start() - 32):m.start()].rstrip()
        is_ptr = before.endswith("*)") or before.endswith("* )")
        sym, is_fn = classify_addr(val, ov_id, ov_ranges, arm9_funcs, ov_funcs, is_ptr)
        if sym:
            addr_info[val] = (sym, is_fn)

    if not addr_info:
        return None, set()

    # Check typedefs / structs defined later in the file; only use built-in types for typed externs
    builtin_ok = re.compile(
        r"^(?:const\s+|volatile\s+)?(?:unsigned\s+|signed\s+)?(?:void|char|short|int|long(?:\s+long)?|float|double|u8|u16|u32|u64|s8|s16|s32|s64)(?:\s*\*)*$"
    )

    decls = []
    declared = set()
    used_syms = set()

    def add_decl(sym: str, decl: str):
        if sym not in declared:
            declared.add(sym)
            if sym not in existing_syms:
                decls.append(decl)

    if strategy == "typed":
        # First handle `#define G ((T *)0x02xxxxxx)` cleanly
        def_types = {}
        for m in DEFINE_CAST_RE.finditer(txt):
            t_str = " ".join(m.group(3).split())
            val = int(m.group(4), 16)
            if val in addr_info and not addr_info[val][1] and builtin_ok.match(t_str) and t_str != "void":
                def_types[val] = t_str

        # Find scalar deref types and ptr cast types for each val
        deref_types = {}
        ptr_types = {}
        total_uses = {}
        for m in HEX_ADDR_RE.finditer(stripped):
            v = int(m.group(1), 16)
            total_uses[v] = total_uses.get(v, 0) + 1
        for m in DEREF_CAST_RE.finditer(stripped):
            t_str = " ".join(m.group(1).split())
            v = int(m.group(2), 16)
            deref_types.setdefault(v, set()).add(t_str)
        for m in PTR_CAST_RE.finditer(stripped):
            t_str = " ".join(m.group(1).split())
            v = int(m.group(2), 16)
            ptr_types.setdefault(v, set()).add(t_str)

        scalar_vals = {}
        array_vals = {}
        for val, (sym, is_fn) in addr_info.items():
            if is_fn:
                continue
            if val in def_types and total_uses.get(val, 0) == 1:
                array_vals[val] = def_types[val]
            elif (
                val in deref_types
                and len(deref_types[val]) == 1
                and len(list(DEREF_CAST_RE.finditer(stripped))) > 0
            ):
                # check if ALL occurrences of val are deref casts of this exact type
                d_cnt = sum(1 for m in DEREF_CAST_RE.finditer(stripped) if int(m.group(2), 16) == val)
                t_str = next(iter(deref_types[val]))
                if d_cnt == total_uses.get(val, 0) and builtin_ok.match(t_str) and t_str != "void":
                    scalar_vals[val] = t_str
            elif val in ptr_types and len(ptr_types[val]) == 1:
                p_cnt = sum(1 for m in PTR_CAST_RE.finditer(stripped) if int(m.group(2), 16) == val)
                d_cnt = sum(1 for m in DEREF_CAST_RE.finditer(stripped) if int(m.group(2), 16) == val)
                t_str = next(iter(ptr_types[val]))
                if d_cnt == 0 and p_cnt == total_uses.get(val, 0) and builtin_ok.match(t_str) and t_str != "void":
                    array_vals[val] = t_str

        def sub_seg(seg: str) -> str:
            # 1. #define macro
            def rep_def(m):
                val = int(m.group(4), 16)
                if val in array_vals:
                    sym = addr_info[val][0]
                    t_str = array_vals[val]
                    add_decl(sym, f"extern {t_str} {sym}[];")
                    used_syms.add(sym)
                    return f"{m.group(1)}{sym}"
                return m.group(0)
            seg = DEFINE_CAST_RE.sub(rep_def, seg)

            # 2. *(T *)0x02xxxxxx -> SYM
            def rep_deref(m):
                val = int(m.group(2), 16)
                if val in scalar_vals:
                    sym = addr_info[val][0]
                    t_str = scalar_vals[val]
                    add_decl(sym, f"extern {t_str} {sym};")
                    used_syms.add(sym)
                    return sym
                return m.group(0)
            seg = DEREF_CAST_RE.sub(rep_deref, seg)

            # 3. (T *)0x02xxxxxx -> SYM
            def rep_ptr(m):
                val = int(m.group(2), 16)
                if val in array_vals:
                    sym = addr_info[val][0]
                    t_str = array_vals[val]
                    add_decl(sym, f"extern {t_str} {sym}[];")
                    used_syms.add(sym)
                    return sym
                return m.group(0)
            seg = PTR_CAST_RE.sub(rep_ptr, seg)

            # 4. Any remaining 0x02xxxxxx -> ((unsigned int)SYM)
            def rep_any(m):
                val = int(m.group(1), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"((unsigned int){sym})"
            seg = HEX_ADDR_RE.sub(rep_any, seg)
            return seg

        new_txt = transform_code_only(txt, sub_seg)
        return insert_decls(new_txt, decls, is_cpp), used_syms

    elif strategy == "uint_cast":
        def sub_seg(seg: str) -> str:
            def rep_any(m):
                val = int(m.group(1), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"((unsigned int){sym})"
            return HEX_ADDR_RE.sub(rep_any, seg)

        new_txt = transform_code_only(txt, sub_seg)
        return insert_decls(new_txt, decls, is_cpp), used_syms

    elif strategy == "struct_addr":
        def sub_seg(seg: str) -> str:
            def rep_any(m):
                val = int(m.group(1), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                    used_syms.add(sym)
                    return f"((unsigned int){sym})"
                add_decl(sym, f"extern struct {{ unsigned char _b[4]; }} {sym};")
                used_syms.add(sym)
                return f"((unsigned int)&{sym})"
            return HEX_ADDR_RE.sub(rep_any, seg)

        new_txt = transform_code_only(txt, sub_seg)
        return insert_decls(new_txt, decls, is_cpp), used_syms

    elif strategy == "void_ptr_cast":
        # Casts `(T *)0x02xxxxxx` -> `(T *)DAT_xxxxxxxx` directly, bare -> `((unsigned int)DAT_xxxxxxxx)`
        def sub_seg(seg: str) -> str:
            def rep_ptr(m):
                val = int(m.group(2), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"({m.group(1)} *){sym}"
            seg = PTR_CAST_RE.sub(rep_ptr, seg)
            def rep_any(m):
                val = int(m.group(1), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"((unsigned int){sym})"
            return HEX_ADDR_RE.sub(rep_any, seg)

        new_txt = transform_code_only(txt, sub_seg)
        return insert_decls(new_txt, decls, is_cpp), used_syms

    elif strategy == "void_arg":
        # Replace `FUN_xxxx(unsigned int, ...)` -> `void *` where bare 0x02xxxxxx is passed as arg 0,
        # and pass `DAT_xxxxxxxx` directly without `(unsigned int)` cast.
        bare_callees = set()
        for m in re.finditer(r"\b(FUN_[0-9a-fA-F_]+)\s*\(\s*0x0?(2[0-9a-fA-F]{6})[uUlL]*\b", stripped):
            val = int(m.group(2), 16)
            if val in addr_info:
                bare_callees.add(m.group(1))
        if not bare_callees:
            return None, set()

        def sub_seg(seg: str) -> str:
            for callee in bare_callees:
                seg = re.sub(
                    rf"(\bextern\b[^;]*\b{re.escape(callee)}\s*\()\s*unsigned\s+int\b",
                    r"\1void *",
                    seg,
                )
            def rep_call_arg(m):
                val = int(m.group(2), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"{m.group(1)}{sym}"
            seg = re.sub(
                r"(\bFUN_[0-9a-fA-F_]+\s*\(\s*)0x0?(2[0-9a-fA-F]{6})[uUlL]*\b",
                rep_call_arg,
                seg,
            )
            def rep_any(m):
                val = int(m.group(1), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"((unsigned int){sym})"
            return HEX_ADDR_RE.sub(rep_any, seg)

        new_txt = transform_code_only(txt, sub_seg)
        return insert_decls(new_txt, decls, is_cpp), used_syms

    elif strategy == "struct_member":
        # Rewrite `T *var = (T *)0x02xxxxxx;` by declaring `extern struct { T f[256]; } SYM;`
        # and substituting `var` -> `SYM.f` (keeping mwccarm base+offset addressing).
        pat_local = re.compile(
            r"\b((?:unsigned\s+|signed\s+)?(?:void\s*\*|char|int|unsigned\s+int|short|unsigned\s+short|unsigned\s+char))\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*\(\s*\1\s*\*\s*\)\s*0x0?(2[0-9a-fA-F]{6})[uUlL]*\s*;"
        )
        m_loc = pat_local.search(stripped)
        if not m_loc:
            return None, set()
        t_elem = " ".join(m_loc.group(1).split())
        var_name = m_loc.group(2)
        val_loc = int(m_loc.group(3), 16)
        if val_loc not in addr_info or addr_info[val_loc][1]:
            return None, set()
        sym_loc = addr_info[val_loc][0]

        def sub_seg(seg: str) -> str:
            # Remove the local declaration statement and replace var_name with sym_loc.f
            seg2, n = pat_local.subn("", seg, count=1)
            if n:
                add_decl(sym_loc, f"extern struct {{ {t_elem} f[256]; }} {sym_loc};")
                used_syms.add(sym_loc)
                seg2 = re.sub(rf"\b{re.escape(var_name)}\b", f"{sym_loc}.f", seg2)
            # Handle any remaining 0x02xxxxxx in the same file
            def rep_ptr(m):
                val = int(m.group(2), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"({m.group(1)} *){sym}"
            seg2 = PTR_CAST_RE.sub(rep_ptr, seg2)
            def rep_any(m):
                val = int(m.group(1), 16)
                if val not in addr_info:
                    return m.group(0)
                sym, is_fn = addr_info[val]
                if is_fn:
                    add_decl(sym, f"extern void {sym}(void);")
                else:
                    add_decl(sym, f"extern unsigned char {sym}[];")
                used_syms.add(sym)
                return f"((unsigned int){sym})"
            return HEX_ADDR_RE.sub(rep_any, seg2)

        new_txt = transform_code_only(txt, sub_seg)
        return insert_decls(new_txt, decls, is_cpp), used_syms

    return None, set()


def process_one(args_tuple):
    p_str, module, ov_id, ov_ranges, arm9_funcs, ov_funcs, dry_run = args_tuple
    p = pathlib.Path(p_str)
    fn = p.stem
    m_addr = re.search(r"([0-9a-fA-F]{8})$", fn)
    if not m_addr:
        return (p_str, "skip_name", "")
    addr = int(m_addr.group(1), 16)
    txt = p.read_text(encoding="utf-8")

    # Quick pre-check before compiling
    cand_check, _ = build_candidate(txt, ov_id, ov_ranges, arm9_funcs, ov_funcs, "typed")
    if cand_check is None:
        return (p_str, "clean", "")

    ver = M.version_marker(txt) or M.CANONICAL
    fl = M.apply_flags_marker(M.DEFAULT_FLAGS, txt)
    is_thumb = "-noThumb" not in fl

    # Compile original to know exact matched byte length
    orig_obj = M.compile_c(p, ver, fl)
    if not orig_obj:
        return (p_str, "orig_compile_fail", "")
    orig_code, _, orig_rinfo = M.extract_func(orig_obj, fn)
    if orig_code is None:
        return (p_str, "orig_extract_fail", "")
    tgt = M.target_bytes(module, addr, len(orig_code))
    orig_ok, orig_diff = M.compare_bytes(tgt, orig_code, orig_rinfo)
    if not orig_ok:
        return (p_str, "orig_mismatch", f"diff={orig_diff}")

    for strat in ("typed", "void_ptr_cast", "uint_cast", "struct_addr", "void_arg", "struct_member"):
        new_txt, used_syms = build_candidate(txt, ov_id, ov_ranges, arm9_funcs, ov_funcs, strat)
        if not new_txt:
            continue
        with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False, encoding="utf-8") as tf:
            tf.write(new_txt)
            tp = pathlib.Path(tf.name)
        try:
            n_obj = M.compile_c(tp, ver, fl)
        finally:
            tp.unlink(missing_ok=True)
        if not n_obj:
            continue
        nc, _, nri = M.extract_func(n_obj, fn)
        if nc is None or len(nc) != len(tgt):
            continue
        ok_b, diff_b = M.compare_bytes(tgt, nc, nri)
        if not ok_b:
            continue
        vrel = M.verify_relocs(addr, tgt, nri, is_thumb)
        if any(r[4] is False for r in vrel):
            continue
        # Ensure all newly referenced symbols actually appear in relocs (no folded/dropped reloc)
        reloc_syms = {r["sym"] for r in nri}
        if not used_syms.issubset(reloc_syms):
            # In C++, extern "C" symbols are unmangled, so exact match works
            continue
        if not dry_run:
            p.write_text(new_txt, encoding="utf-8")
        return (p_str, "converted", f"{strat} ({len(used_syms)} syms)")

    return (p_str, "manual", f"strategies failed")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--scope", choices=["arm9", "overlays", "all"], default="arm9")
    ap.add_argument("--workers", type=int, default=max(1, min(8, os.cpu_count() or 4)))
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--report", default="scratch/deraw_report.json")
    args = ap.parse_args()

    ov_ranges = load_overlay_ranges()
    arm9_funcs, ov_funcs = load_func_maps()

    work = []
    if args.scope in ("arm9", "all"):
        for p in sorted((REPO / "src/arm9").glob("FUN_*.c")):
            txt = p.read_text(encoding="utf-8")
            if HEX_ADDR_RE.search(strip_comments_strings(txt)):
                work.append((str(p), "arm9", None, ov_ranges, arm9_funcs, ov_funcs, args.dry_run))
    if args.scope in ("overlays", "all"):
        for ov_dir in sorted((REPO / "src").glob("ov[0-9][0-9][0-9]")):
            oid = int(ov_dir.name[2:])
            mod = ov_dir.name
            for p in sorted(ov_dir.glob("FUN_*.c")):
                txt = p.read_text(encoding="utf-8")
                if HEX_ADDR_RE.search(strip_comments_strings(txt)):
                    work.append((str(p), mod, oid, ov_ranges, arm9_funcs, ov_funcs, args.dry_run))

    if args.limit > 0:
        work = work[:args.limit]

    print(f"Scanning {len(work)} candidate files (scope={args.scope}, workers={args.workers}, dry_run={args.dry_run})...")
    counts = {}
    manual = []
    converted = []
    with concurrent.futures.ProcessPoolExecutor(max_workers=args.workers) as ex:
        for i, (p_str, status, detail) in enumerate(ex.map(process_one, work), 1):
            counts[status] = counts.get(status, 0) + 1
            if status == "converted":
                converted.append((p_str, detail))
            elif status not in ("clean",):
                manual.append((p_str, status, detail))
            if i % 100 == 0 or i == len(work):
                print(f"  [{i}/{len(work)}] {counts}", flush=True)

    rep_path = REPO / args.report
    rep_path.parent.mkdir(parents=True, exist_ok=True)
    rep_path.write_text(json.dumps({
        "scope": args.scope,
        "counts": counts,
        "converted_count": len(converted),
        "manual_count": len(manual),
        "manual": manual,
    }, indent=2) + "\n", encoding="utf-8")
    print(f"Done. Summary: {counts}. Report written to {args.report}")


if __name__ == "__main__":
    main()
