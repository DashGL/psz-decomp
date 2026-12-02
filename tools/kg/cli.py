#!/usr/bin/env python3
"""Query & Blast-Radius CLI for the PSZ Baseline Code + Asset Knowledge Graph.

Examples:
  python3 tools/kg/cli.py stats
  python3 tools/kg/cli.py impact sound_music_sfx
  python3 tools/kg/cli.py impact cutscenes_fmv
  python3 tools/kg/cli.py impact cutscenes_vn
  python3 tools/kg/cli.py impact maps_scenes_sets
  python3 tools/kg/cli.py impact FUN_020910bc
  python3 tools/kg/cli.py assets --by-category
  python3 tools/kg/cli.py assets --by-format
  python3 tools/kg/cli.py diff baseline.sqlite current.sqlite
"""

from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
DEFAULT_DB = REPO_ROOT / "port/build/kg/psz_kg.sqlite"


def open_db(path: Path) -> sqlite3.Connection:
    if not path.is_file():
        print(f"ERROR: Knowledge graph DB not found: {path}\nRun: python3 tools/kg/build_kg.py", file=sys.stderr)
        raise SystemExit(2)
    return sqlite3.connect(str(path))


def cmd_stats(conn: sqlite3.Connection) -> None:
    cur = conn.cursor()
    fn_tot = cur.execute("SELECT COUNT(*) FROM functions").fetchone()[0]
    fn_stub = cur.execute("SELECT COUNT(*) FROM functions WHERE status='stubbed'").fetchone()[0]
    fn_shim = cur.execute("SELECT COUNT(*) FROM functions WHERE status='shimmed'").fetchone()[0]
    fn_read = cur.execute("SELECT COUNT(*) FROM functions WHERE status LIKE '%readable%'").fetchone()[0]
    calls = cur.execute("SELECT COUNT(*) FROM call_edges").fetchone()[0]
    drefs = cur.execute("SELECT COUNT(*) FROM data_refs").fetchone()[0]
    a_tot, a_sz, a_dsz, a_hits = cur.execute(
        "SELECT COUNT(*), SUM(size_bytes), SUM(decomp_bytes), SUM(CASE WHEN e2e_hits>0 THEN 1 ELSE 0 END) FROM assets"
    ).fetchone()
    m_tot = cur.execute("SELECT COUNT(*) FROM asset_members").fetchone()[0]
    print("=== PSZ Knowledge Graph Stats ===")
    print(f"  Functions      : {fn_tot:,} (readable={fn_read:,}, shimmed={fn_shim:,}, stubbed={fn_stub:,})")
    print(f"  Static Edges   : {calls:,} CALLS, {drefs:,} REFS_DATA")
    print(f"  NitroFS Assets : {a_tot:,} files ({a_sz/(1024*1024):.2f} MiB card / {a_dsz/(1024*1024):.2f} MiB unpacked)")
    print(f"  Inner Members  : {m_tot:,} (inside NARC / ZARC / SDAT)")
    if a_hits:
        print(f"  Runtime E2E Hit: {a_hits:,}/{a_tot:,} files ({100.0*a_hits/a_tot:.1f}%)")


def cmd_impact(conn: sqlite3.Connection, target: str) -> None:
    cur = conn.cursor()

    # 1. Exact function target?
    fn = cur.execute("SELECT name, module, addr, layer, status, subsystem, source_path, loc FROM functions WHERE name=?", (target,)).fetchone()
    if fn:
        callers = [r[0] for r in cur.execute("SELECT DISTINCT caller FROM call_edges WHERE callee=?", (target,))]
        callees = [r[0] for r in cur.execute("SELECT DISTINCT callee FROM call_edges WHERE caller=?", (target,))]
        loaders = cur.execute("SELECT pattern, category FROM loader_links WHERE func_name=?", (target,)).fetchall()
        print(f"=== Impact: Function {fn[0]} ===")
        print(f"  Module/Layer : {fn[1]} / {fn[3]} ({fn[4]})  subsystem={fn[5]}  loc={fn[7]}")
        print(f"  Source       : {fn[6]}")
        print(f"  Callers ({len(callers)}) : {', '.join(callers[:15])}{' ...' if len(callers)>15 else ''}")
        print(f"  Callees ({len(callees)}) : {', '.join(callees[:15])}{' ...' if len(callees)>15 else ''}")
        if loaders:
            print(f"  Asset Links  : {loaders}")
        return

    # 2. Migration category?
    cat = cur.execute("SELECT id, label, target_formats, modding_unlock, e2e_stages, gamestates FROM categories WHERE id=?", (target,)).fetchone()
    if cat:
        cid, label, tfmt, unlock, stages, gstates = cat
        fcnt, mcnt, sz, dsz, hits = cur.execute(
            "SELECT COUNT(*), COALESCE(SUM(inner_count),0), COALESCE(SUM(size_bytes),0), COALESCE(SUM(decomp_bytes),0), SUM(CASE WHEN e2e_hits>0 THEN 1 ELSE 0 END) FROM assets WHERE category=?",
            (cid,),
        ).fetchone()
        fn_cnt, stub_cnt = cur.execute(
            "SELECT COUNT(*), SUM(CASE WHEN status='stubbed' THEN 1 ELSE 0 END) FROM functions WHERE subsystem=?",
            (cid,),
        ).fetchone()
        mods = cur.execute(
            "SELECT module, COUNT(*) FROM functions WHERE subsystem=? GROUP BY module ORDER BY COUNT(*) DESC LIMIT 10",
            (cid,),
        ).fetchall()
        fmts = cur.execute(
            "SELECT inner_format, COUNT(*), SUM(size_bytes) FROM assets WHERE category=? GROUP BY inner_format ORDER BY COUNT(*) DESC LIMIT 10",
            (cid,),
        ).fetchall()
        m_fmts = cur.execute(
            "SELECT m.member_format, COUNT(*) FROM asset_members m JOIN assets a ON a.path=m.asset_path WHERE a.category=? GROUP BY m.member_format ORDER BY COUNT(*) DESC LIMIT 10",
            (cid,),
        ).fetchall()
        loaders = cur.execute("SELECT DISTINCT func_name, pattern FROM loader_links WHERE category=?", (cid,)).fetchall()
        size_label = "XL" if (fcnt > 1000 or fn_cnt > 1000) else ("L" if (fcnt > 200 or fn_cnt > 200) else ("M" if fcnt > 30 else "S"))
        print(f"=== Impact: Category `{cid}` ({label}) [Estimated Scope: {size_label}] ===")
        print(f"  Target Format : {tfmt}")
        print(f"  Modding Unlock: {unlock}")
        print(f"  Assets        : {fcnt:,} files ({mcnt:,} inner members) | {sz/(1024*1024):.2f} MiB card / {dsz/(1024*1024):.2f} MiB unpacked")
        if hits:
            print(f"  Runtime Hits  : {hits:,}/{fcnt:,} files exercised in E2E logs")
        print(f"  Code Footprint: {fn_cnt:,} functions ({stub_cnt or 0} stubs) across {len(mods)} modules: {', '.join(f'{m}({c})' for m,c in mods)}")
        print(f"  Asset Formats : {', '.join(f'{f}:{c}' for f,c,_ in fmts)}")
        if m_fmts:
            print(f"  Inner Members : {', '.join(f'{f}:{c}' for f,c in m_fmts)}")
        print(f"  Key Loaders   : {', '.join(f'{fn}->{p}' for fn,p in loaders[:10])}")
        print(f"  GameStates    : {gstates}")
        print(f"  E2E Coverage  : {stages}")
        return

    # 3. Top-level directory or inner format or module?
    by_dir = cur.execute(
        "SELECT COUNT(*), COALESCE(SUM(inner_count),0), COALESCE(SUM(size_bytes),0), COALESCE(SUM(decomp_bytes),0) FROM assets WHERE top_dir=?",
        (target.rstrip("/"),),
    ).fetchone()
    if by_dir and by_dir[0] > 0:
        cats = cur.execute("SELECT category, COUNT(*) FROM assets WHERE top_dir=? GROUP BY category", (target.rstrip("/"),)).fetchall()
        fmts = cur.execute("SELECT inner_format, COUNT(*) FROM assets WHERE top_dir=? GROUP BY inner_format ORDER BY COUNT(*) DESC", (target.rstrip("/"),)).fetchall()
        print(f"=== Impact: ROM Directory `{target}/` ===")
        print(f"  Assets    : {by_dir[0]:,} files ({by_dir[1]:,} inner members) | {by_dir[2]/(1024*1024):.2f} MiB card / {by_dir[3]/(1024*1024):.2f} MiB unpacked")
        print(f"  Categories: {', '.join(f'{c}:{n}' for c,n in cats)}")
        print(f"  Formats   : {', '.join(f'{f}:{n}' for f,n in fmts[:12])}")
        return

    by_fmt = cur.execute(
        "SELECT COUNT(*), COALESCE(SUM(size_bytes),0) FROM assets WHERE inner_format=? OR ext=?",
        (target.upper(), target.lower() if target.startswith(".") else "." + target.lower()),
    ).fetchone()
    m_fmt = cur.execute("SELECT COUNT(*), COALESCE(SUM(size_bytes),0) FROM asset_members WHERE member_format=?", (target.upper(),)).fetchone()
    if (by_fmt and by_fmt[0] > 0) or (m_fmt and m_fmt[0] > 0):
        print(f"=== Impact: Asset Format `{target}` ===")
        print(f"  Top-level files : {by_fmt[0]:,} ({by_fmt[1]/(1024*1024):.2f} MiB)")
        print(f"  Inner members   : {m_fmt[0]:,} ({m_fmt[1]/(1024*1024):.2f} MiB)")
        return

    print(f"No matching function, category, ROM dir, or format found for '{target}'.")


def cmd_assets(conn: sqlite3.Connection, mode: str) -> None:
    cur = conn.cursor()
    if mode == "category":
        print(f"{'Category':20s} {'Files':>6s} {'Members':>8s} {'Card MiB':>9s} {'Decomp MiB':>10s}  Target Open Format")
        print("-" * 105)
        for cid, fcnt, mcnt, sz, dsz, tfmt in cur.execute(
            """
            SELECT c.id, COUNT(a.path), COALESCE(SUM(a.inner_count),0),
                   COALESCE(SUM(a.size_bytes),0), COALESCE(SUM(a.decomp_bytes),0), c.target_formats
            FROM categories c LEFT JOIN assets a ON a.category=c.id
            GROUP BY c.id ORDER BY SUM(a.size_bytes) DESC
            """
        ):
            print(f"{cid:20s} {fcnt:6d} {mcnt:8d} {sz/(1024*1024):9.2f} {dsz/(1024*1024):10.2f}  {tfmt}")
    elif mode == "format":
        print("=== Top-Level Unpacked Formats ===")
        for fmt, cnt, sz in cur.execute("SELECT inner_format, COUNT(*), SUM(decomp_bytes) FROM assets GROUP BY inner_format ORDER BY COUNT(*) DESC LIMIT 25"):
            print(f"  {fmt:14s}: {cnt:5d} files  {sz/(1024*1024):7.2f} MiB")
        print("\n=== Inner Archive Member Formats (NARC/ZARC/SDAT) ===")
        for fmt, cnt, sz in cur.execute("SELECT member_format, COUNT(*), SUM(size_bytes) FROM asset_members GROUP BY member_format ORDER BY COUNT(*) DESC LIMIT 25"):
            print(f"  {fmt:14s}: {cnt:5d} members  {sz/(1024*1024):7.2f} MiB")
    elif mode == "untested":
        rows = cur.execute(
            "SELECT category, COUNT(*), SUM(CASE WHEN e2e_hits>0 THEN 1 ELSE 0 END) FROM assets GROUP BY category ORDER BY COUNT(*) DESC"
        ).fetchall()
        for cid, tot, hits in rows:
            print(f"  {cid:20s}: {hits:5d}/{tot:5d} runtime-hit ({100.0*hits/max(1,tot):5.1f}%)")


def cmd_diff(base_path: Path, cur_path: Path) -> None:
    b = open_db(base_path)
    c = open_db(cur_path)
    b_stubs = {r[0] for r in b.execute("SELECT name FROM functions WHERE status='stubbed'")}
    c_stubs = {r[0] for r in c.execute("SELECT name FROM functions WHERE status='stubbed'")}
    b_funcs = {r[0] for r in b.execute("SELECT name FROM functions")}
    c_funcs = {r[0] for r in c.execute("SELECT name FROM functions")}
    print("=== PSZ Knowledge Graph Diff ===")
    print(f"  Functions : {len(b_funcs):,} -> {len(c_funcs):,} (delta {len(c_funcs)-len(b_funcs):+d})")
    print(f"  Stubs     : {len(b_stubs):,} -> {len(c_stubs):,} (eliminated={len(b_stubs-c_stubs)}, added={len(c_stubs-b_stubs)})")
    if c_stubs - b_stubs:
        print(f"  NEW STUBS : {', '.join(sorted(c_stubs - b_stubs)[:20])}")
    if b_stubs - c_stubs:
        print(f"  RESOLVED  : {', '.join(sorted(b_stubs - c_stubs)[:20])}")


def main() -> int:
    ap = argparse.ArgumentParser(description="PSZ Knowledge Graph Query & Impact CLI")
    ap.add_argument("--db", type=Path, default=DEFAULT_DB)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("stats")
    p_imp = sub.add_parser("impact")
    p_imp.add_argument("target")
    p_ast = sub.add_parser("assets")
    p_ast.add_argument("--by-category", action="store_true")
    p_ast.add_argument("--by-format", action="store_true")
    p_ast.add_argument("--untested", action="store_true")
    p_dif = sub.add_parser("diff")
    p_dif.add_argument("baseline", type=Path)
    p_dif.add_argument("current", type=Path)
    args = ap.parse_args()

    if args.cmd == "diff":
        cmd_diff(args.baseline, args.current)
        return 0

    conn = open_db(args.db)
    if args.cmd == "stats":
        cmd_stats(conn)
    elif args.cmd == "impact":
        cmd_impact(conn, args.target)
    elif args.cmd == "assets":
        if args.by_format:
            cmd_assets(conn, "format")
        elif args.untested:
            cmd_assets(conn, "untested")
        else:
            cmd_assets(conn, "category")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
