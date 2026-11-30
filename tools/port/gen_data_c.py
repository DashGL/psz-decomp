"""Stage A.2 — Relocatable Data, Vtable, & Symbol-Alias Generator for PC Port.

Scans ARM9 + all 32 overlays (ov000..ov031) along with every external data symbol
referenced across src/arm9/ and src/ovNNN/ and generates:

  1. port/generated/psz_data_mem.h       — memory arena & runtime loader API
  2. port/generated/psz_data_mem.c       — contiguous backing buffers for ARM9 and
                                           ov000..ov031 + runtime pointer-relocation
                                           table (zero copyrighted ROM bytes embedded)
  3. port/generated/psz_data_aliases.S   — linker symbol aliases mapping every
                                           DAT_xxxxxxxx / DAT_overlay_N__xxxxxxxx
                                           to its exact offset inside the backing arena
  4. port/generated/psz_data_manifest.json — complete audit report: arena sizes,
                                             relocation counts, symbol inventory, and
                                             any Ghidra-missed indirect entry points

Run:
    python tools/port/gen_data_c.py
"""
import argparse
import json
import pathlib
import re
import struct

REPO = pathlib.Path(__file__).resolve().parents[2]

ARM9_BASE = 0x02000000
ARM9_DATA_START = 0x020EB940  # 16-byte aligned start of ARM9 rodata/data tail
ARM9_BSS_START = 0x02101880   # arm9.yaml bss_start
ARM9_BSS_END = 0x0211E640     # arm9.yaml bss_end

GAMESTATE_TABLE_ADDR = 0x020EBBBC
GAMESTATE_COUNT = 19
ENEMY_FACTORY_TABLE_ADDR = 0x020F24C0
ENEMY_FACTORY_COUNT = 69
HUD_MODE_TABLE_ADDR = 0x020F2610
HUD_MODE_COUNT = 19

TOK_RE = re.compile(
    r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", re.S
)
DATA_SYM_RE = re.compile(
    r"\b((?:DAT|D|G|UNK|data|ARR|A|B|END|PTR|lbl)_(?:(?:alias|a)_)?(?:overlay_(\d+)__)?([0-9a-fA-F]{8}))\b"
)
FUNC_SYM_RE = re.compile(
    r"\b(FUN_(?:overlay_(\d+)__)?([0-9a-fA-F]{8}))\b"
)


def parse_overlays_yaml():
    yml = (REPO / "assets/extracted/arm9_overlays/overlays.yaml").read_text(encoding="utf-8")
    overlays = {}
    cur = {}
    for line in yml.splitlines():
        s = line.strip()
        if s.startswith("- id:"):
            if "id" in cur:
                overlays[cur["id"]] = cur
            cur = {"id": int(s.split(":")[1].strip())}
        elif ":" in s and cur:
            k, v = s.split(":", 1)
            k, v = k.strip(), v.strip()
            if k in ("base_address", "code_size", "bss_size", "ctor_start", "ctor_end", "file_id"):
                cur[k] = int(v)
            elif k == "file_name":
                cur[k] = v
    if "id" in cur:
        overlays[cur["id"]] = cur
    return overlays


def load_function_inventory():
    arm9_funcs = {}  # addr -> (name, size)
    ov_funcs = {}    # oid -> {addr -> (name, size)}
    pat = re.compile(r"name=(\S+)\s+module=(\S+)\s+addr=0x([0-9a-fA-F]+)\s+size=0x([0-9a-fA-F]+)")
    for fname in ("symbols.txt", "overlay_symbols.txt"):
        for line in (REPO / "config/arm9" / fname).read_text(encoding="utf-8").splitlines():
            m = pat.match(line.strip())
            if not m:
                continue
            name, mod, addr, sz = m.group(1), m.group(2), int(m.group(3), 16), int(m.group(4), 16)
            if mod in ("arm9", "main"):
                arm9_funcs[addr] = (name, sz)
            else:
                m_ov = re.search(r"(\d+)$", mod)
                if m_ov:
                    ov_funcs.setdefault(int(m_ov.group(1)), {})[addr] = (name, sz)
    # Ghidra-missed ARM9 indirect callback functions implemented in port/shim/
    for addr in (
        0x02012c10, 0x02012c24,
        0x020127ec, 0x02012800, 0x02012810, 0x02012824,
        0x02012828, 0x02012848, 0x02012858, 0x02012874,
        0x020188d8,
        0x0201f9e8, 0x0201fa34, 0x0201fae8,
        0x0201fd98, 0x0201ffb0, 0x02020000,
        0x02040b44,
        0x020464a0, 0x020487b0, 0x02049fe8, 0x0204a47c, 0x0204cc5c,
        0x0205910c, 0x02059134,
        0x0206eae4, 0x0206f054, 0x0206f2a8, 0x020703e0,
        0x02078d54, 0x020a7478, 0x020ac408, 0x020b4960, 0x020c3740,
        # StageManager PMF dispatch table handlers (DAT_020ec2f8[0..14])
        0x0207fb1c, 0x0207fb38, 0x0207fc10, 0x0207fd8c,
        0x0207fd38, 0x0207fd98, 0x0207fe14, 0x0207fe54,
        0x0207ff78, 0x0208005c, 0x02080068, 0x0208009c,
        # Packet handler callbacks (UNK_020f9b50)
        0x020732f8, 0x02073470, 0x020734fc, 0x020739a4,
        0x02073a94, 0x02073af0, 0x02073b10,
        0x02076b40, 0x0208c308, 0x0208eb98,
        0x0209cd60, 0x0209cd6c, 0x0209cde8, 0x0209ce24,
        0x0209ce34, 0x0209ce44,
        0x0208c398, 0x0208c4a0, 0x0208c544, 0x0208c634,
        0x0208c814, 0x0208c918, 0x0208c978, 0x0208ccdc,
        0x0208cf48, 0x0208d000, 0x0208d21c, 0x0208d250,
        0x02085fc8, 0x020861dc,
        0x0204f4e8, 0x0204f8e8,
        0x020a98a4, 0x020b2ffc,
        # NPC/Party-AI condition callbacks (D_020f5a0c[4..19]) + D_020f4568[0]
        0x020b7f34, 0x020b7f50, 0x020b7f74, 0x020b7f94, 0x020b7fb4,
        0x020979ec,
        # Party-AI state machine callbacks (DAT_020fb200[1..14])
        0x020993ec, 0x0209dda8, 0x0209deb0, 0x02099258,
        0x02099e40, 0x02099e84, 0x02099eb4,
        0x02099088, 0x020990a8, 0x0209c998, 0x0209c9ac,
        0x0209e3c8, 0x0209e408, 0x020c66d0, 0x020c67cc,
        0x020c67d0, 0x020c6918, 0x020c6c44, 0x020c6c54, 0x020c6c8c,
        0x0209f410, 0x0209f47c, 0x020b78c4, 0x020b982c, 0x020c6d5c,
        # Enemy Wave Manager (DAT_020f9798) + 3-hit combo callbacks + Equip PMFs + text-table cb + anim events + hit cb
        0x0206db94, 0x0206dd98, 0x0206de0c,
        0x0206ec38, 0x0206ed5c, 0x0206ee80,
        0x020ac684, 0x020ac7ec, 0x0209e218,
        0x02075f80, 0x02076158, 0x020b9a1c, 0x02094f8c,
        # Reyburn boss camera controller (DAT_020fa7ac[0..1] + spline helper)
        0x02083864, 0x02083904, 0x02083c08, 0x02091bb4,
    ):
        arm9_funcs.setdefault(addr, (f"FUN_{addr:08x}", 0x10))
    # Ghidra-missed Slot-0 overlay GameState callbacks implemented in port/shim/gamestate_entries.c
    for oid, addrs in (
        (2, (0x0211e690, 0x0211e6fc, 0x0211e720)),
        (5, (0x0211e640, 0x0211e660, 0x0211e670)),
        (6, (0x0211f2d4, 0x0211f2ec, 0x0211f2fc)),
        (8, (0x0211eb5c, 0x0211ebc4, 0x0211ebe8)),
        (16, (0x0211ff04, 0x02120074)),
        (0, (0x0211e640, 0x0211e690, 0x0211e6a4, 0x0211e6c0)),
        (14, (0x0212002c, 0x021211e0, 0x021211f4, 0x02121220, 0x02121268, 0x02121444, 0x02121484, 0x02121770)),
        (11, (0x0211e7c8, 0x0211e9b0, 0x021211a0, 0x02121324, 0x02121344, 0x02121374, 0x02121390, 0x021213b8, 0x02122008, 0x0212216c, 0x0212219c, 0x021221fc, 0x02122560, 0x02122afc, 0x02122b44, 0x02122f00, 0x02122f68, 0x02122f98, 0x021232b8)),
        (17, (
            0x0211e658, 0x0211fb4c, 0x0211fc80, 0x0211fca0, 0x0211fcbc, 0x0211ff8c, 0x02120004, 0x02120060,
            0x021200b4, 0x021200dc, 0x02120134, 0x02120168, 0x021201b4, 0x021201e4, 0x0212021c, 0x02120660,
            0x02120780, 0x02120874, 0x02120964, 0x02120988, 0x02120a28, 0x02120ad8, 0x02120b70, 0x02120b74,
            0x02120c3c, 0x02120c4c, 0x02120c68, 0x02120c7c, 0x02120c90, 0x02120cd0, 0x02120cd4, 0x02120d08,
            0x02120db8, 0x02120ee0, 0x02120ee8, 0x02120ef8, 0x02120f08, 0x02120f18, 0x02120f28, 0x02120f38,
            0x02120f48, 0x0212127c, 0x021212b0, 0x02121304, 0x02121358, 0x0212149c, 0x021214ac, 0x021214c0,
            0x02121564, 0x02121578, 0x021218cc, 0x0212193c, 0x02121a38, 0x02121a70, 0x02121c78, 0x02121c90,
            0x02121d90, 0x02121fc4, 0x021221f4, 0x021225b8, 0x021225dc, 0x02122650, 0x02122684, 0x021237ec,
            0x021238c0, 0x021238dc, 0x02123b10, 0x02123b54, 0x02123c60, 0x02123c9c, 0x02123ce0, 0x02123d94,
            0x02123da0, 0x02123dbc, 0x02123dd8, 0x02123ff8, 0x02124040, 0x02124070, 0x021240d8, 0x021240fc,
            0x0212411c, 0x02124130, 0x02124144, 0x021243c4, 0x021244c0, 0x021244d4, 0x021244e8, 0x02124560,
            0x02124614, 0x02124684, 0x021246a4, 0x021246c4, 0x021246e4, 0x02124704, 0x02124718, 0x02124800,
            0x02124a08, 0x02124a14, 0x02124a20, 0x02124a2c, 0x02124a40, 0x02124a4c, 0x02124a58, 0x02124a64,
            0x02124aa4, 0x02124aa8, 0x02124aac, 0x02124ab0, 0x02124ab4, 0x02124b80, 0x02124bf8, 0x02124c10,
        )),
        (4, (
            0x0211e640, 0x0211e8d8, 0x0211ea30, 0x0211eecc, 0x0211f0e8, 0x021202e8, 0x02120488,
            # HUD[0] live Field HUD widgets (ov004_hud0_widgets.c)
            0x0211ef64, 0x0211f084, 0x0211f3f8, 0x0211f49c, 0x0211f4a8, 0x0211f4d4, 0x0211f56c,
            0x0211f66c, 0x0211f7f8, 0x0211f920, 0x0211f9c0, 0x0211faac, 0x0211fb08, 0x0211fc94,
            0x0211fd2c, 0x0211fdfc, 0x0211ff2c, 0x02120130, 0x02129b94, 0x02129bb4, 0x02129d64,
            0x0212a3cc, 0x0212afdc, 0x0212b004, 0x0212b0a8, 0x0212b1f0, 0x0212b34c, 0x0212b854,
            0x0212b864,
            # HUD[7] Death / Return to City Menu (ov004_hud_death.c)
            0x02127594, 0x02127610, 0x02127640, 0x02127688, 0x0212769c, 0x02127720, 0x02127754,
            0x0212790c, 0x02127984, 0x021279c8, 0x02127a4c, 0x02127aa0,
            0x0212058c, 0x021205a0, 0x0212063c, 0x0212066c, 0x02120678, 0x02120694, 0x021206b8,
            0x02120724, 0x02120800, 0x02120aac, 0x02120b48, 0x02120c6c, 0x02120e1c, 0x02120fb4,
            0x0212108c, 0x02121370, 0x021213fc, 0x0212146c, 0x02121518, 0x02121554, 0x02121590,
            0x02121628, 0x02121794, 0x02121800, 0x02121884, 0x021218c4, 0x02121974, 0x0212198c,
            0x02121a18, 0x02121a8c, 0x02121abc, 0x02121af0, 0x02121b68, 0x02121b8c, 0x02121c04,
            # HUD[6] Mags (ov004_hud_mags.c)
            0x02121c5c, 0x02121cbc, 0x02121d08, 0x02121d44, 0x02121d68, 0x02121e54, 0x02121e7c,
            0x02121ea0, 0x02121eb4, 0x02121ed8, 0x02121f34, 0x02121f84, 0x021221d0, 0x02122314,
            0x02122558, 0x021227a0, 0x021227e4, 0x021228f8, 0x02123038,
            # HUD[5] Equip (ov004_hud_equip.c)
            0x021231e4, 0x02123254, 0x02123278, 0x021232c4, 0x0212340c, 0x02123434, 0x0212348c,
            0x021234e4, 0x02123854, 0x02123974, 0x02123e78, 0x02124108,
            # HUD[4] Items (ov004_hud_items.c)
            0x02124ad4, 0x02124b4c, 0x02124ba0, 0x02124cd4, 0x02124cfc, 0x02124d28, 0x02124d74,
            0x021250f8, 0x021252a4, 0x021252c4, 0x02125348, 0x0212539c, 0x0212542c, 0x021254f8,
            0x02125780, 0x02125794, 0x0212597c, 0x02125d94, 0x02125ec8, 0x02126258, 0x021262e4,
            0x02126340, 0x0212683c, 0x0212688c,
            # HUD[3] Palette (ov004_hud_palette.c)
            0x02126950, 0x021269d4, 0x021269fc, 0x02126b30, 0x02126b98, 0x02126bd4, 0x02126e00,
            0x02126e70, 0x02126f9c, 0x02127060, 0x02127118, 0x0212713c, 0x02127154, 0x02127284,
            0x021272dc, 0x021273d4, 0x0212740c, 0x0212747c, 0x021274dc, 0x0212751c,
            0x02127568, 0x02127584, 0x0212758c,
            0x02127ad8, 0x02127b34, 0x02127be8, 0x02127c34, 0x02127c90, 0x02127cdc,
            # HUD[10] Full Area Map (ov004_hud_map.c)
            0x02127d54, 0x02127dac, 0x02127e4c,
            0x02127e88,
            0x02127eb0, 0x02127ed8, 0x02127f7c, 0x02128000, 0x0212806c,
            0x02128160, 0x0212816c, 0x02128190, 0x021281b4, 0x02128458, 0x021284d4, 0x021289b8,
            0x02128a00,
            0x02128a80, 0x02128b2c, 0x02128b78, 0x02128b90, 0x02128bb4, 0x02128be0, 0x02128d40,
            0x02129468, 0x021294ac,
            0x02129520, 0x0212954c, 0x02129574, 0x021295b8, 0x02129608, 0x021297c0, 0x02129874,
            0x02129920, 0x02129958, 0x0212997c,
            0x0212aa68, 0x0212aaec, 0x0212ab38, 0x0212aba0, 0x0212ac1c, 0x0212ac40, 0x0212ace0,
            0x0212ad0c, 0x0212adec, 0x0212ae80,
            0x0212bcac, 0x0212bde0, 0x0212be58, 0x0212bea4, 0x0212c108, 0x0212c124,
            0x0212c138, 0x0212c1c8, 0x0212c224, 0x0212c2d4, 0x0212c354, 0x0212c3a8,
            0x0212c4f0, 0x0212c510, 0x0212c524,
        )),
        (12, (
            0x0211eb90, 0x0211ebd4, 0x02120938, 0x0212094c, 0x02120958, 0x0212096c, 0x02120974, 0x0212098c,
            0x021209b4, 0x021209e4, 0x02120aac, 0x02120ae4, 0x02120b0c, 0x02120b2c, 0x02120bc8, 0x02120c00,
            0x02120c2c, 0x02121424, 0x021214e4, 0x02121e48, 0x02121e68, 0x02121ea0, 0x021228bc, 0x02122a80,
            0x02122ae0, 0x02122b08, 0x02122b28, 0x02122c0c, 0x02122c64, 0x02122e14, 0x02122f30, 0x02122ffc,
            0x021231d8, 0x02123be0, 0x02124fc4, 0x02125178, 0x021251c4, 0x02125c00, 0x02125c84, 0x02126188,
            0x021261bc, 0x0212630c, 0x02126468, 0x021268d0, 0x02126c70, 0x02126c74, 0x02127114, 0x021274a0, 0x02127b88, 0x02127bb8,
            0x02127f4c, 0x02128920, 0x02128a1c, 0x02128d4c, 0x02128d60, 0x02128d70, 0x021293d8, 0x0212948c,
            0x02129538, 0x02129554, 0x02129574, 0x02129598, 0x0212a3a8, 0x0212af20, 0x0212af68, 0x0212afd0, 0x0212b304,
            0x0212b5d0, 0x0212bca0, 0x0212bd3c, 0x0212c000, 0x0212c07c, 0x0212ce78, 0x0212ceb8, 0x0212cf68, 0x0212d088, 0x021319d8, 0x02132dd8, 0x021336f8,
            0x02133730, 0x021341b4, 0x02134890, 0x02134968, 0x021349b4, 0x02134a0c, 0x02134e90, 0x02134fc0,
            0x02135300, 0x02135bc4, 0x02135bec, 0x0213611c, 0x02136160,
        )),
        (19, (
            0x02198b04, 0x0219b844, 0x0219b93c, 0x0219b9c0, 0x0219ba9c, 0x0219bbe0, 0x0219bdf8, 0x0219be08,
            0x0219be0c, 0x0219be10, 0x0219be14, 0x0219be7c, 0x0219be80, 0x0219bf48, 0x0219bfac, 0x0219bfb0,
            0x0219c090, 0x0219c270, 0x0219c2b4, 0x0219c410, 0x0219c7a4, 0x0219c7d0, 0x0219c98c, 0x0219cb34,
            0x0219cbb8, 0x0219cc68, 0x0219ccbc, 0x0219ccc0, 0x0219cd28, 0x0219cd2c,
        )),
        (20, (
            0x02198590, 0x0219859c, 0x0219a0b8, 0x0219a0c8, 0x0219a238, 0x0219a9f4, 0x0219a9f8, 0x0219aa34,
            0x0219aa38, 0x0219aad0, 0x0219ae34, 0x0219ae6c, 0x0219ae90, 0x0219b1c4, 0x0219b1e8, 0x0219b1ec,
            0x0219b1f0, 0x0219b224, 0x0219b9e4, 0x0219bc24, 0x0219bc30, 0x0219bcdc, 0x0219c480, 0x0219c768,
            0x0219cc80, 0x0219cd00, 0x0219cec4, 0x0219d1a4, 0x0219d1a8, 0x0219d1b8, 0x0219d3ec, 0x0219d3f0,
            0x0219d478, 0x0219d9f0, 0x0219dcb0, 0x0219dcb4, 0x0219dcf0, 0x0219dcf4, 0x0219df08, 0x0219df0c,
            0x0219e240, 0x0219e42c, 0x0219e430, 0x0219e5dc, 0x0219e5e0, 0x0219e8bc, 0x0219eb70, 0x0219eb74,
            0x0219ed14, 0x0219ed18,
        )),
        (21, (
            0x02197fc4, 0x021983c8, 0x02199650, 0x0219965c, 0x0219967c, 0x02199f0c, 0x02199f44, 0x02199f70,
            0x0219ae88, 0x0219b6d4, 0x0219b71c, 0x0219b720, 0x0219b724, 0x0219ba1c, 0x0219bb10, 0x0219c04c,
            0x0219c2fc, 0x0219c344, 0x0219c3b8, 0x0219c598, 0x0219c5dc, 0x0219c5fc, 0x0219c928, 0x0219c958,
            0x0219c990, 0x0219ced8, 0x0219cf1c, 0x0219cf60, 0x0219d298, 0x0219d2b8, 0x0219d39c, 0x0219d45c,
            0x0219d46c, 0x0219d488, 0x0219d614, 0x0219d7a0, 0x0219d82c, 0x0219d8fc, 0x0219d9ac, 0x0219da0c,
            0x0219dc5c, 0x0219e2c4, 0x0219e3c4, 0x0219e434, 0x0219e454, 0x0219e538, 0x0219e74c, 0x0219e780,
            0x0219e9e4, 0x0219ea60, 0x0219ec58, 0x0219eca0, 0x0219ed14, 0x0219ed2c, 0x0219ed84, 0x0219eebc,
            0x0219efa4, 0x0219efb0, 0x0219f01c, 0x0219f020, 0x0219f030, 0x0219f43c, 0x0219f51c, 0x0219f8c0,
            0x0219f934, 0x0219fa8c, 0x0219fac4, 0x0219fd28, 0x0219fda8, 0x0219feb8, 0x0219ffd4, 0x0219ffd8,
        )),
        (22, (
            0x021991cc, 0x02199238, 0x02199308, 0x02199368, 0x021994dc, 0x021995d8, 0x02199738, 0x021998f0,
            0x02199c4c, 0x02199c54, 0x02199dd8, 0x02199f04, 0x0219a120, 0x0219a154, 0x0219a4e4, 0x0219a900,
            0x0219a90c, 0x0219aa6c, 0x0219ac7c, 0x0219b24c, 0x0219b554, 0x0219b590, 0x0219b5d0, 0x0219b5dc,
            0x0219b674, 0x0219b688, 0x0219b6c0, 0x0219b6cc, 0x0219b720, 0x0219b76c, 0x0219b7a0, 0x0219b7ac,
            0x0219b8a8, 0x0219b920, 0x0219b93c, 0x0219b950, 0x0219ba34, 0x0219ba48, 0x0219bb18, 0x0219bb3c,
            0x0219bb48, 0x0219bbcc, 0x0219bbf8, 0x0219bc1c, 0x0219bc28, 0x0219bdc8, 0x0219c1a0, 0x0219c1b4,
            0x0219c774, 0x0219c7dc, 0x0219c888, 0x0219c898, 0x0219ca20, 0x0219ca70, 0x0219cf94, 0x0219d098,
            0x0219d0c8, 0x0219d264, 0x0219d270, 0x0219d378, 0x0219d388, 0x0219d3c0, 0x0219d3cc, 0x0219d418,
            0x0219d480, 0x0219d4b4, 0x0219d4c0, 0x0219d568, 0x0219d5d4, 0x0219d624, 0x0219d630, 0x0219d6d0,
            0x0219d724, 0x0219d730, 0x0219d964, 0x0219d970, 0x0219da40, 0x0219db20, 0x0219db5c, 0x0219dbdc,
            0x0219dcf0, 0x0219e2d0, 0x0219e308, 0x0219e334, 0x0219e658, 0x0219e690, 0x0219e95c, 0x0219e9c0,
            0x0219ea7c, 0x0219eac8, 0x0219ead0, 0x0219ed9c, 0x0219edd4, 0x0219ee00, 0x0219eea8, 0x0219eed4,
            0x0219f0cc, 0x0219f624, 0x0219f6fc, 0x021a00b8, 0x021a0540, 0x021a0558, 0x021a074c, 0x021a0750,
            0x021a0754, 0x021a07bc, 0x021a095c,
        )),
        (23, (
            0x02197f80, 0x02197fb0, 0x02198744, 0x021989c4, 0x021989c8, 0x02198a04, 0x02198a08, 0x02198a18,
            0x02198dec, 0x02198df0, 0x021993bc, 0x021993cc, 0x02199568, 0x021995d8, 0x021996b0, 0x021996b4,
            0x021996f0, 0x021996f4, 0x02199780, 0x02199784, 0x02199994, 0x02199998, 0x021999e8, 0x021999ec,
            0x02199d6c, 0x02199e68, 0x0219a370, 0x0219a384, 0x0219a3ac, 0x0219a3b0, 0x0219a42c, 0x0219a430,
            0x0219a4d4, 0x0219aa18, 0x0219acb4, 0x0219acb8, 0x0219ae6c, 0x0219af68, 0x0219b0bc, 0x0219b1d4,
            0x0219b3ec, 0x0219b3f0, 0x0219b43c, 0x0219b754, 0x0219b99c, 0x0219b9a0, 0x0219b9b0, 0x0219b9ec,
            0x0219bdac, 0x0219bdc4, 0x0219bdc8, 0x0219bdcc, 0x0219bde0, 0x0219c0dc, 0x0219c0e0, 0x0219c0fc,
            0x0219c470, 0x0219c474, 0x0219c6d0, 0x0219cc3c, 0x0219cd00, 0x0219cd04, 0x0219cd28, 0x0219cd2c,
            0x0219cd30, 0x0219ce28, 0x0219ce64, 0x0219ce68,
        )),
        (24, (
            0x02198444, 0x02198454, 0x021985f4, 0x021985fc, 0x02198668, 0x02198670, 0x021986ac, 0x021986b0,
            0x0219873c, 0x02198740, 0x02198938, 0x02198940, 0x021989ac, 0x021989b4, 0x02198b3c, 0x02198b40,
            0x02198d6c, 0x02198d70, 0x021998bc, 0x021999b8, 0x021999f4, 0x02199a04, 0x02199c08, 0x02199c0c, 0x02199c84,
            0x02199c88, 0x02199cc4, 0x02199cc8, 0x02199d50, 0x02199d54, 0x02199e44, 0x02199e7c, 0x0219a08c,
            0x0219a0b0, 0x0219a0b4, 0x0219a0b8, 0x0219a110, 0x0219a258, 0x0219a25c, 0x0219a8e0, 0x0219a8f0,
            0x0219a9cc, 0x0219a9f0, 0x0219a9fc, 0x0219aa38, 0x0219aa3c, 0x0219aac8, 0x0219aacc, 0x0219ab08,
            0x0219ab0c, 0x0219af6c, 0x0219af7c, 0x0219b010, 0x0219b048, 0x0219b054, 0x0219b090, 0x0219b094,
            0x0219b17c, 0x0219b1d8, 0x0219b1dc, 0x0219b358, 0x0219b3a8, 0x0219b3ac, 0x0219b4d4, 0x0219b564,
            0x0219b568, 0x0219bbd4, 0x0219bc04, 0x0219bc14, 0x0219bd04, 0x0219bd34, 0x0219bd38, 0x0219be08,
            0x0219be14, 0x0219be50, 0x0219be54, 0x0219bee0, 0x0219bee4, 0x0219bf3c, 0x0219bf40,
        )),
        (25, (
            0x02197f80, 0x02197fac, 0x02197fb0, 0x0219803c, 0x02198040, 0x02198210, 0x02198214, 0x02198274,
            0x021982cc, 0x021982d0, 0x02198a2c, 0x02198ad4, 0x02198ad8, 0x02198b4c, 0x02198b50, 0x0219931c,
            0x0219932c, 0x02199538, 0x0219953c, 0x02199578, 0x0219957c, 0x02199608, 0x0219960c, 0x02199690,
            0x021996a4, 0x02199814, 0x02199818, 0x0219992c, 0x0219a450, 0x0219a460, 0x0219a6fc, 0x0219a700,
            0x0219a73c, 0x0219a740, 0x0219a7e0, 0x0219a7e4, 0x0219a820, 0x0219a828, 0x0219a8a4, 0x0219a8ac,
            0x0219a8e8, 0x0219a8f0, 0x0219a96c, 0x0219a974,
        )),
        (26, (
            0x02198340, 0x02198350, 0x021984dc, 0x021984fc, 0x02198538, 0x0219853c, 0x021985c8, 0x021985cc,
            0x02198618, 0x02198644, 0x0219864c, 0x0219898c, 0x02198990, 0x02198b04, 0x02198b08, 0x02198c30,
            0x02198cc0, 0x02198cc4, 0x02199330, 0x02199360, 0x02199370, 0x0219941c, 0x0219944c, 0x02199450,
            0x02199520, 0x0219952c, 0x02199568, 0x0219956c, 0x021995f8, 0x021995fc, 0x0219969c, 0x021996a0,
            0x02199d2c, 0x02199d3c, 0x02199e3c, 0x02199e48, 0x02199e84, 0x02199e88, 0x02199f10, 0x02199f14,
            0x02199f9c, 0x0219a0bc, 0x0219a0c8, 0x0219a124, 0x0219a128, 0x0219a180, 0x0219a184, 0x0219a218,
            0x0219a25c, 0x0219a268, 0x0219a390, 0x0219a420, 0x0219a424, 0x0219ac38, 0x0219ac68, 0x0219ac78,
            0x0219ad78, 0x0219ada8, 0x0219adac, 0x0219ae94, 0x0219aea0, 0x0219aedc, 0x0219aee0, 0x0219af68,
            0x0219af6c, 0x0219afc4, 0x0219afc8,
        )),
        (27, (
            0x02197fc4, 0x021986ac, 0x021986dc, 0x02198708, 0x0219870c, 0x02198784, 0x02198788, 0x021987cc,
            0x02198860, 0x02198864, 0x02198dd8, 0x02198e04, 0x02199330, 0x0219935c, 0x02199540, 0x02199544,
            0x021995ac, 0x021995b0, 0x021995d4, 0x021995d8, 0x021995dc, 0x02199618, 0x0219961c, 0x0219987c,
            0x02199928, 0x02199cf0, 0x0219a260, 0x0219a4d8, 0x0219a4dc, 0x0219a684, 0x0219a694, 0x0219a6d0,
            0x0219a6f0, 0x0219a790, 0x0219a794, 0x0219a854, 0x0219a864, 0x0219a8bc, 0x0219a8ec, 0x0219a8f4,
            0x0219a98c, 0x0219aa60, 0x0219aa70, 0x0219ae90, 0x0219aea0, 0x0219af70, 0x0219af94, 0x0219afa0,
            0x0219afdc, 0x0219afe0, 0x0219b0c8, 0x0219b124, 0x0219b128, 0x0219b2ac, 0x0219b2fc, 0x0219b300,
            0x0219b3bc, 0x0219b3c0, 0x0219b4e8, 0x0219b578, 0x0219b57c, 0x0219bbe8, 0x0219bc18, 0x0219bc28,
            0x0219bcd4, 0x0219bd04, 0x0219bd08, 0x0219bdd8, 0x0219bde4, 0x0219be20, 0x0219be24, 0x0219beb0,
            0x0219beb4, 0x0219bf0c, 0x0219bf10,
        )),
        (28, (
            0x02197f80, 0x0219808c, 0x02198c70, 0x02198c80, 0x02198dd8, 0x02198ddc, 0x02198e18, 0x02198e1c,
            0x02198ebc, 0x02198ec0, 0x02198efc, 0x02198f04, 0x02198f80, 0x02198f88, 0x02199004, 0x0219900c,
            0x02199048, 0x02199050, 0x0219908c, 0x02199090, 0x02199a30, 0x02199a40, 0x02199ca4, 0x02199ca8,
            0x02199d14, 0x02199d24, 0x02199e38, 0x02199e3c, 0x02199e78, 0x02199e7c, 0x02199f08, 0x02199f0c,
            0x02199f68, 0x02199f6c, 0x0219a108, 0x0219a10c, 0x0219a72c, 0x0219a73c, 0x0219a80c, 0x0219a830,
            0x0219a83c, 0x0219a878, 0x0219a87c, 0x0219a910, 0x0219a914, 0x0219a9bc, 0x0219a9c0, 0x0219aa9c,
            0x0219aaa0, 0x0219b5ec, 0x0219b5fc, 0x0219b788, 0x0219b78c, 0x0219b7c8, 0x0219b7cc, 0x0219b834,
            0x0219b838, 0x0219b94c, 0x0219b95c, 0x0219b9c8, 0x0219b9cc, 0x0219bb3c, 0x0219bb40,
        )),
        (29, (
            0x02197f80, 0x021981b8, 0x021981bc, 0x02198204, 0x02198208, 0x02198290, 0x02198294, 0x021982fc,
            0x021985b0, 0x021985b4, 0x021985fc, 0x02198604, 0x02198718, 0x02198748, 0x0219884c, 0x021991bc,
            0x021991cc, 0x021992ec, 0x02199c14, 0x02199c24, 0x02199d04, 0x02199d08, 0x02199d80, 0x02199dac,
            0x0219a0e8, 0x0219a124, 0x0219a12c, 0x0219a1a0, 0x0219a1a4, 0x0219a2dc, 0x0219a2e0, 0x0219a4ac,
            0x0219a4b0, 0x0219b484, 0x0219b494, 0x0219b4d0, 0x0219b4d4, 0x0219b53c, 0x0219b540, 0x0219b57c,
            0x0219b588, 0x0219b5c4, 0x0219b5d0, 0x0219b61c, 0x0219b7f4, 0x0219b830, 0x0219b83c, 0x0219b860,
            0x0219b864, 0x0219b868,
        )),
        (30, (
            0x02197f80, 0x02197fbc, 0x02197fcc, 0x0219809c, 0x021980a0, 0x021980dc, 0x021980e0, 0x0219816c,
            0x02198170, 0x021981d0, 0x02198208, 0x0219820c, 0x02198490, 0x02198494, 0x02198a1c, 0x02198a20,
            0x02198a5c, 0x02198a60, 0x02198aec, 0x02198af0, 0x02198b98, 0x02198b9c, 0x02198d64, 0x02198e94,
            0x021994a0, 0x021994b0, 0x02199e88, 0x0219a3b0, 0x0219a40c, 0x0219a410, 0x0219a470, 0x0219a474,
            0x0219a4ac, 0x0219a508, 0x0219a50c, 0x0219a548, 0x0219a54c, 0x0219a5fc, 0x0219a600, 0x0219a6c8,
            0x0219a7cc, 0x0219a8e8, 0x0219ab04, 0x0219ab08,
        )),
        (31, (
            0x02197f80, 0x02197fc8, 0x02197fcc, 0x02198154, 0x02198198, 0x021981a8, 0x02198688, 0x021986b0,
            0x021986ec, 0x021986f0, 0x0219884c, 0x02198cd0, 0x02198cf8, 0x02198db4, 0x02198db8, 0x02198eb0,
            0x02198eb4, 0x02198ef4, 0x02198ef8, 0x02198f04, 0x02198f74, 0x02198fc4, 0x02199044, 0x021990a0,
            0x021990e0, 0x021990e4, 0x0219941c, 0x02199430, 0x0219968c, 0x0219a658, 0x0219a740, 0x0219a9bc,
            0x0219aa70, 0x0219aab0, 0x0219aac0, 0x0219ab44, 0x0219ab50, 0x0219abb0, 0x0219abbc, 0x0219ac40,
            0x0219ac9c, 0x0219aca0, 0x0219acf4, 0x0219acf8, 0x0219ad50, 0x0219ad5c, 0x0219adb0, 0x0219adb4,
            0x0219af50, 0x0219af54, 0x0219b070, 0x0219b500, 0x0219bfac, 0x0219c0e0,
        )),
    ):
        for addr in addrs:
            ov_funcs.setdefault(oid, {}).setdefault(addr, (f"FUN_overlay_{oid}__{addr:08x}", 0x10))
    return arm9_funcs, ov_funcs


def load_banked_src_funcs():
    """Return set of all function names actually backed by src/ or port/shim/."""
    banked = set()
    src_dir = REPO / "src"
    if src_dir.is_dir():
        for p in src_dir.rglob("FUN_*.c"):
            banked.add(p.stem)
    # Also include functions defined in port/shim/*.c
    shim_dir = REPO / "port" / "shim"
    if shim_dir.is_dir():
        fn_re = re.compile(r"^[ \t]*(?:[A-Za-z_][A-Za-z0-9_ \t\*]*)\b(FUN_(?:overlay_\d+__)?[0-9a-fA-F]{8})[ \t]*\(", re.M)
        for sf in shim_dir.glob("*.c"):
            txt = sf.read_text(encoding="utf-8")
            for m in fn_re.finditer(txt):
                line_end = txt.find("\n", m.start())
                line = txt[m.start():line_end if line_end != -1 else len(txt)].strip()
                if not line.startswith("extern ") and not line.endswith(";"):
                    banked.add(m.group(1))
    return banked


def collect_referenced_data_symbols():
    """Scan all src/arm9/*.c and src/ovNNN/*.c for referenced data symbols."""
    # Map: (module, sym_name) -> addr
    arm9_syms = {}     # sym_name -> addr
    ov_syms = {}       # oid -> {sym_name -> addr}
    global_name_collisions = {}  # sym_name -> set of modules

    def scan_file(p: pathlib.Path, oid):
        txt = TOK_RE.sub(" ", p.read_text(encoding="utf-8"))
        for m in DATA_SYM_RE.finditer(txt):
            sym, ov_tag, hex8 = m.group(1), m.group(2), m.group(3)
            addr = int(hex8, 16)
            if ov_tag is not None:
                t_oid = int(ov_tag)
                ov_syms.setdefault(t_oid, {})[sym] = addr
            elif ARM9_BASE <= addr < ARM9_BSS_END:
                arm9_syms[sym] = addr
            elif oid is not None:
                # Legacy unqualified overlay symbol like DAT_0212xxxx inside ovNNN
                ov_syms.setdefault(oid, {})[sym] = addr
                global_name_collisions.setdefault(sym, set()).add(f"ov{oid:03d}")

    for p in sorted((REPO / "src/arm9").glob("FUN_*.c")):
        scan_file(p, None)
    for ov_dir in sorted((REPO / "src").glob("ov[0-9][0-9][0-9]")):
        oid = int(ov_dir.name[2:])
        for p in sorted(ov_dir.glob("FUN_*.c")):
            scan_file(p, oid)
    shim_dir = REPO / "port" / "shim"
    if shim_dir.is_dir():
        for p in sorted(shim_dir.glob("*.c")):
            scan_file(p, None)

    return arm9_syms, ov_syms, {k: sorted(v) for k, v in global_name_collisions.items() if len(v) > 1}


def resolve_enemy_factory_overlays(ov_funcs):
    """Map each enemy factory slot 0..68 to its exact Slot-1 overlay ID using DAT_020f2740 stage grouping."""
    arm9_bin = (REPO / "assets/extracted/arm9/arm9.bin").read_bytes()
    enemy_overlay_by_id = {}
    for eid in range(1, 9):    enemy_overlay_by_id[eid] = 24  # Gurhacia Valley
    for eid in range(9, 15):   enemy_overlay_by_id[eid] = 25  # Ozette Wetlands
    for eid in range(15, 22):  enemy_overlay_by_id[eid] = 26  # Rioh Snowfield
    for eid in range(22, 28):  enemy_overlay_by_id[eid] = 27  # Makara Ruins
    for eid in range(28, 35):  enemy_overlay_by_id[eid] = 28  # Oblivion City Paru
    for eid in range(35, 42):  enemy_overlay_by_id[eid] = 29  # Arca Plant
    for eid in range(42, 52):  enemy_overlay_by_id[eid] = 30  # Dark Shrine
    for eid in range(52, 61):  enemy_overlay_by_id[eid] = 23  # Special / Eternal Tower
    enemy_overlay_by_id[61] = 20  # boss_dragon (Reyburn)
    enemy_overlay_by_id[62] = 21  # boss_octopus (Octo Diablo)
    enemy_overlay_by_id[63] = 22  # boss_robot (Chaos & Mobius / Humilias)
    enemy_overlay_by_id[65] = 22  # boss_robot_cmb
    enemy_overlay_by_id[66] = 31  # boss_mother (Mother Trinity)
    enemy_overlay_by_id[67] = 31  # boss_mother_piece
    enemy_overlay_by_id[68] = 19  # boss_darkfalz (Dark Falz)

    slot_map = {}  # addr_of_table_word -> (oid, target_addr, sym_or_None)
    for i in range(ENEMY_FACTORY_COUNT):
        word_addr = ENEMY_FACTORY_TABLE_ADDR + 4 * i
        w = struct.unpack_from("<I", arm9_bin, word_addr - ARM9_BASE)[0]
        if w == 0:
            continue
        target = w & ~1
        expected_oid = enemy_overlay_by_id.get(i)
        if expected_oid is not None and target in ov_funcs.get(expected_oid, {}):
            slot_map[word_addr] = (expected_oid, target, ov_funcs[expected_oid][target][0])
            continue
        matches = [oid for oid in range(19, 32) if target in ov_funcs.get(oid, {})]
        if len(matches) == 1:
            oid = matches[0]
            slot_map[word_addr] = (oid, target, ov_funcs[oid][target][0])
        elif expected_oid is not None:
            slot_map[word_addr] = (expected_oid, target, None)
        elif len(matches) > 1:
            oid = matches[0]
            slot_map[word_addr] = (oid, target, ov_funcs[oid][target][0])
        else:
            slot_map[word_addr] = (None, target, None)
    return slot_map


def scan_module_relocs(mod_name, oid, blob, base, data_start, code_end, bss_end,
                       arm9_funcs, ov_funcs, banked_funcs,
                       gamestate_map=None, enemy_factory_map=None):
    """Scan aligned 4-byte words in [data_start, code_end) for internal pointers."""
    relocs = []
    missing_funcs = []
    my_funcs = arm9_funcs if oid is None else ov_funcs.get(oid, {})
    func_ranges = [(a, a + sz) for a, (_, sz) in my_funcs.items()] if oid is not None else []

    start_off = ((data_start - base) + 3) & ~3
    end_off = len(blob) & ~3

    for off in range(start_off, end_off, 4):
        src_addr = base + off
        if func_ranges and any(fa <= src_addr < fe for fa, fe in func_ranges):
            continue
        w = struct.unpack_from("<I", blob, off)[0]
        if w == 0:
            continue

        # 1. Explicit GameStateTable[19] overlay callbacks (ARM9 only)
        if gamestate_map and src_addr in gamestate_map:
            t_oid, t_addr, t_sym = gamestate_map[src_addr]
            if t_sym and t_sym in banked_funcs:
                relocs.append((off, "func", t_sym, t_addr))
            else:
                missing_funcs.append({"from": f"0x{src_addr:08x}", "module": f"ov{t_oid:03d}", "target": f"0x{t_addr:08x}", "source": "GameStateTable"})
            continue

        # 2. Explicit EnemyFactoryTable[69] overlay callbacks (ARM9 only)
        if enemy_factory_map and src_addr in enemy_factory_map:
            t_oid, t_addr, t_sym = enemy_factory_map[src_addr]
            if t_sym and t_sym in banked_funcs:
                relocs.append((off, "func", t_sym, t_addr))
            else:
                missing_funcs.append({"from": f"0x{src_addr:08x}", "module": f"ov{t_oid:03d}" if t_oid is not None else "slot1", "target": f"0x{t_addr:08x}", "source": "EnemyFactoryTable"})
            continue

        # 3. ARM9 function pointer (exact or Thumb |1)
        t_even = w & ~1
        if w in arm9_funcs or ((w & 1) and t_even in arm9_funcs):
            fname = arm9_funcs[t_even][0]
            if fname in banked_funcs:
                relocs.append((off, "func", fname, t_even))
            else:
                missing_funcs.append({"from": f"0x{src_addr:08x}", "module": "arm9", "target": f"0x{t_even:08x}", "source": mod_name})
            continue

        # 4. Overlay-local function pointer
        if oid is not None and (w in my_funcs or ((w & 1) and t_even in my_funcs)):
            fname = my_funcs[t_even][0]
            if fname in banked_funcs:
                relocs.append((off, "func", fname, t_even))
            else:
                missing_funcs.append({"from": f"0x{src_addr:08x}", "module": mod_name, "target": f"0x{t_even:08x}", "source": mod_name})
            continue

        # 5. ARM9 data/rodata/bss pointer
        if ARM9_DATA_START <= w < ARM9_BSS_END:
            relocs.append((off, "arm9_data", "g_arm9_mem", w - ARM9_DATA_START))
            continue

        # 6. Overlay-local data/rodata/bss pointer
        if oid is not None and data_start <= w < bss_end:
            relocs.append((off, "ov_data", f"g_ov{oid:03d}_mem", w - data_start))
            continue

    return relocs, missing_funcs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out-dir", default="port/generated")
    args = ap.parse_args()

    out_dir = REPO / args.out_dir
    out_dir.mkdir(parents=True, exist_ok=True)

    overlays = parse_overlays_yaml()
    arm9_funcs, ov_funcs = load_function_inventory()
    banked_funcs = load_banked_src_funcs()
    arm9_syms, ov_syms, collisions = collect_referenced_data_symbols()

    arm9_bin = (REPO / "assets/extracted/arm9/arm9.bin").read_bytes()

    # Build exact GameStateTable[19] callback map + ov004 HUD mode table (DAT_020f2610[19][4])
    gamestate_map = {}
    for i in range(GAMESTATE_COUNT):
        row_addr = GAMESTATE_TABLE_ADDR + 20 * i
        ov_id, fn_e, fn_u, fn_x, _ = struct.unpack_from("<5I", arm9_bin, row_addr - ARM9_BASE)
        for field_idx, w in enumerate((fn_e, fn_u, fn_x), 1):
            if w == 0:
                continue
            t_addr = w & ~1
            sym = ov_funcs.get(ov_id, {}).get(t_addr, (None, 0))[0]
            gamestate_map[row_addr + 4 * field_idx] = (ov_id, t_addr, sym)
    for i in range(HUD_MODE_COUNT):
        row_addr = HUD_MODE_TABLE_ADDR + 16 * i
        fn_e, fn_u, fn_x, _ = struct.unpack_from("<4I", arm9_bin, row_addr - ARM9_BASE)
        for field_idx, w in enumerate((fn_e, fn_u, fn_x)):
            if w == 0:
                continue
            t_addr = w & ~1
            sym = ov_funcs.get(4, {}).get(t_addr, (None, 0))[0]
            if not sym or sym not in banked_funcs:
                sym = "FUN_overlay_4__021202ff"  # safe no-op HUD fallback
            gamestate_map[row_addr + 4 * field_idx] = (4, t_addr, sym)

    enemy_factory_map = resolve_enemy_factory_overlays(ov_funcs)

    # Compute arenas for ARM9 + ov000..ov031
    arenas = []
    all_relocs = {}
    all_missing = []

    # ARM9 arena: covers [ARM9_DATA_START, ARM9_BSS_END)
    # Also check if any referenced ARM9 DAT_ symbol sits below ARM9_DATA_START (in .text gaps)
    low_arm9_syms = {s: a for s, a in arm9_syms.items() if a < ARM9_DATA_START}
    arm9_arena_base = min(low_arm9_syms.values()) & ~0xF if low_arm9_syms else ARM9_DATA_START
    # Actually keep ARM9 data arena starting at ARM9_BASE if low symbols exist, or separate?
    # Better: keep g_arm9_mem covering [ARM9_BASE, ARM9_BSS_END) = 1.17 MiB! That way even
    # literal-pool / in-text rodata symbols (like 0x0200xxxx tables) resolve seamlessly with
    # zero special cases!
    arm9_arena_base = ARM9_BASE
    arm9_arena_size = ARM9_BSS_END - ARM9_BASE
    arm9_rom_size = len(arm9_bin)

    arm9_relocs, arm9_miss = scan_module_relocs(
        "arm9", None, arm9_bin, ARM9_BASE, ARM9_DATA_START, ARM9_BSS_START, ARM9_BSS_END,
        arm9_funcs, ov_funcs, banked_funcs, gamestate_map, enemy_factory_map,
    )
    # Adjust arm9_data target offsets to be relative to ARM9_BASE
    arm9_relocs_adj = []
    for off, kind, sym, arg in arm9_relocs:
        if kind == "arm9_data":
            arg = (ARM9_DATA_START - ARM9_BASE) + arg
        arm9_relocs_adj.append((off, kind, sym, arg))

    arenas.append({
        "name": "arm9",
        "c_var": "g_arm9_mem",
        "rom_file": "arm9/arm9.bin",
        "base": arm9_arena_base,
        "rom_size": arm9_rom_size,
        "total_size": arm9_arena_size,
        "data_start": ARM9_DATA_START,
        "reloc_count": len(arm9_relocs_adj),
        "symbol_count": len(arm9_syms),
    })
    all_relocs["arm9"] = arm9_relocs_adj
    all_missing.extend(arm9_miss)

    # Overlays ov000..ov031
    for oid in range(32):
        ov = overlays[oid]
        base = ov["base_address"]
        code_size = ov["code_size"]
        bss_size = ov["bss_size"]
        total_size = code_size + bss_size
        ov_bin = (REPO / "assets/extracted/arm9_overlays" / ov["file_name"]).read_bytes()

        # Find end of last known function in this overlay to locate its rodata/data tail
        of = ov_funcs.get(oid, {})
        if of:
            last_addr = max(of.keys())
            data_start = (last_addr + of[last_addr][1] + 3) & ~3
            # Clamp in case ctor_start or referenced .rodata symbols sit BEFORE .init ctors!
            if ov["ctor_start"] and ov["ctor_start"] < data_start:
                data_start = ov["ctor_start"] & ~3
            osym_addrs = [a for a in ov_syms.get(oid, {}).values() if base <= a < base + code_size]
            if osym_addrs:
                min_ro = min(osym_addrs) & ~3
                if min_ro < data_start:
                    data_start = min_ro
        else:
            data_start = base

        ov_relocs, ov_miss = scan_module_relocs(
            f"ov{oid:03d}", oid, ov_bin, base, data_start, base + code_size, base + total_size,
            arm9_funcs, ov_funcs, banked_funcs,
        )
        ov_relocs_adj = []
        for off, kind, sym, arg in ov_relocs:
            if kind == "arm9_data":
                arg = (ARM9_DATA_START - ARM9_BASE) + arg
            elif kind == "ov_data":
                arg = (data_start - base) + arg
            ov_relocs_adj.append((off, kind, sym, arg))

        arenas.append({
            "name": f"ov{oid:03d}",
            "c_var": f"g_ov{oid:03d}_mem",
            "rom_file": f"arm9_overlays/{ov['file_name']}",
            "base": base,
            "rom_size": code_size,
            "total_size": total_size,
            "data_start": data_start,
            "ctor_start": ov["ctor_start"],
            "ctor_end": ov["ctor_end"],
            "reloc_count": len(ov_relocs_adj),
            "symbol_count": len(ov_syms.get(oid, {})),
        })
        all_relocs[f"ov{oid:03d}"] = ov_relocs_adj
        all_missing.extend(ov_miss)

    # ---- Emit port/generated/psz_data_mem.h ----
    h_lines = [
        "/* Auto-generated by tools/port/gen_data_c.py — DO NOT HAND-EDIT. */",
        "#ifndef PSZ_PORT_DATA_MEM_H",
        "#define PSZ_PORT_DATA_MEM_H",
        "",
        "#include <stdint.h>",
        "#include <stddef.h>",
        "",
        "#ifdef __cplusplus",
        'extern "C" {',
        "#endif",
        "",
    ]
    for a in arenas:
        h_lines.append(
            f"extern unsigned char {a['c_var']}[0x{a['total_size']:x}]; "
            f"/* {a['name']}: base=0x{a['base']:08x}, rom=0x{a['rom_size']:x} */"
        )
    h_lines += [
        "",
        "/* Loads raw module .rodata/.data images from an extracted ROM directory */",
        "int psz_port_load_extracted_data(const char *extracted_dir);",
        "",
        "/* Patches all internal vtable/dispatch/string pointers in ARM9 + ov000..ov031 */",
        "void psz_port_apply_relocs(void);",
        "",
        "#ifdef __cplusplus",
        "}",
        "#endif",
        "#endif /* PSZ_PORT_DATA_MEM_H */",
        "",
    ]
    (out_dir / "psz_data_mem.h").write_text("\n".join(h_lines), encoding="utf-8")

    # ---- Emit port/generated/psz_data_mem.c ----
    # Gather all unique function symbols referenced in relocs
    ext_funcs = sorted({
        sym for rlist in all_relocs.values() for (_, kind, sym, _) in rlist if kind == "func"
    })
    c_lines = [
        "/* Auto-generated by tools/port/gen_data_c.py — DO NOT HAND-EDIT.",
        " * Zero copyrighted ROM bytes are embedded here: call psz_port_load_extracted_data()",
        " * against your legal extracted retail ROM, then psz_port_apply_relocs().",
        " */",
        '#include "psz_data_mem.h"',
        "#include <stdio.h>",
        "#include <string.h>",
        "",
        "/* Backing contiguous memory arenas (16-byte aligned) */",
    ]
    for a in arenas:
        c_lines.append(f"__attribute__((aligned(16))) unsigned char {a['c_var']}[0x{a['total_size']:x}];")
    c_lines += [
        "",
        "/* External function declarations for vtables, dispatch tables, and ctors */",
    ]
    for fn in ext_funcs:
        c_lines.append(f"extern void {fn}(void);")
    c_lines += [
        "",
        "typedef struct PszArenaLoadSpec {",
        "    unsigned char *buf;",
        "    const char *rel_path;",
        "    size_t rom_size;",
        "    size_t total_size;",
        "} PszArenaLoadSpec;",
        "",
        "static const PszArenaLoadSpec k_arena_specs[] = {",
    ]
    for a in arenas:
        c_lines.append(
            f'    {{ {a["c_var"]}, "{a["rom_file"]}", 0x{a["rom_size"]:x}u, 0x{a["total_size"]:x}u }},'
        )
    c_lines += [
        "};",
        "",
        "int psz_port_load_extracted_data(const char *extracted_dir) {",
        "    char path[512];",
        "    size_t i;",
        "    for (i = 0; i < sizeof(k_arena_specs) / sizeof(k_arena_specs[0]); i++) {",
        "        FILE *f;",
        "        size_t nread;",
        "        memset(k_arena_specs[i].buf, 0, k_arena_specs[i].total_size);",
        '        snprintf(path, sizeof(path), "%s/%s", extracted_dir, k_arena_specs[i].rel_path);',
        '        f = fopen(path, "rb");',
        "        if (!f) return -(int)(i + 1);",
        "        nread = fread(k_arena_specs[i].buf, 1, k_arena_specs[i].rom_size, f);",
        "        fclose(f);",
        "        if (nread != k_arena_specs[i].rom_size) return -(int)(i + 100);",
        "    }",
        "    return 0;",
        "}",
        "",
        "static inline void write_ptr32(unsigned char *arena, uint32_t off, uintptr_t val) {",
        "    uint32_t v32 = (uint32_t)val;",
        "    memcpy(arena + off, &v32, sizeof(v32));",
        "}",
        "",
        "void psz_port_apply_relocs(void) {",
    ]
    for a in arenas:
        rlist = all_relocs[a["name"]]
        if not rlist:
            continue
        c_lines.append(f"    /* {a['name']}: {len(rlist)} relocations */")
        for off, kind, sym, arg in rlist:
            if kind == "func":
                c_lines.append(f"    write_ptr32({a['c_var']}, 0x{off:x}u, (uintptr_t)&{sym});")
            else:
                c_lines.append(f"    write_ptr32({a['c_var']}, 0x{off:x}u, (uintptr_t)({sym} + 0x{arg:x}u));")
    c_lines += [
        "}",
        "",
    ]
    (out_dir / "psz_data_mem.c").write_text("\n".join(c_lines), encoding="utf-8")

    # ---- Emit port/generated/psz_data_aliases.S ----
    # Portable ELF/WASM symbol aliases (note: Mach-O adds leading '_' automatically if compiled with macro)
    s_lines = [
        "/* Auto-generated by tools/port/gen_data_c.py — DO NOT HAND-EDIT.",
        " * Maps every DAT_xxxxxxxx / DAT_overlay_N__xxxxxxxx symbol to its exact",
        " * byte offset inside g_arm9_mem / g_ovNNN_mem so overlapping accesses match.",
        " */",
        "#ifdef __APPLE__",
        "#define PSZ_SYM(x) _##x",
        "#else",
        "#define PSZ_SYM(x) x",
        "#endif",
        "",
        ".macro PSZ_ALIAS name, base, off",
        "    .globl PSZ_SYM(\\name)",
        "    .set PSZ_SYM(\\name), PSZ_SYM(\\base) + \\off",
        ".endm",
        "",
        "/* ARM9 data symbols */",
    ]
    for sym, addr in sorted(arm9_syms.items(), key=lambda kv: (kv[1], kv[0])):
        s_lines.append(f"PSZ_ALIAS {sym}, g_arm9_mem, 0x{addr - ARM9_BASE:x}")

    emitted_global = set(arm9_syms.keys())
    for oid in range(32):
        osym = ov_syms.get(oid, {})
        if not osym:
            continue
        base = overlays[oid]["base_address"]
        s_lines.append(f"\n/* ov{oid:03d} data symbols */")
        for sym, addr in sorted(osym.items(), key=lambda kv: (kv[1], kv[0])):
            if sym in emitted_global:
                continue  # skip legacy colliding unqualified overlay names until de-rawed
            emitted_global.add(sym)
            s_lines.append(f"PSZ_ALIAS {sym}, g_ov{oid:03d}_mem, 0x{addr - base:x}")
    s_lines.append("")
    (out_dir / "psz_data_aliases.S").write_text("\n".join(s_lines), encoding="utf-8")

    # ---- Emit port/generated/psz_data_arenas_wasm.S ----
    # Defines contiguous .bss arenas + every DAT_* label at its exact byte offset
    # inside the same section (required by LLVM WasmObjectWriter, which needs .size
    # on every global data symbol and disallows cross-object .set base+offset).
    ws_lines = [
        "/* Auto-generated by tools/port/gen_data_c.py — DO NOT HAND-EDIT.",
        " * Contiguous wasm32 .bss arenas with exact-offset DAT_* labels.",
        " */",
    ]
    sym_by_arena = {"arm9": arm9_syms}
    for oid in range(32):
        sym_by_arena[f"ov{oid:03d}"] = ov_syms.get(oid, {})

    emitted_wasm = set()
    for a in arenas:
        aname = a["name"]
        c_var = a["c_var"]
        base = a["base"]
        tot = a["total_size"]
        ws_lines.append(f'\n.section .bss.{aname},"",@')
        ws_lines.append(".p2align 4")
        ws_lines.append(f".globl {c_var}")
        ws_lines.append(f"{c_var}:")
        entries = []
        for sym, addr in sym_by_arena.get(aname, {}).items():
            off = addr - base
            if 0 <= off < tot and sym not in emitted_wasm:
                emitted_wasm.add(sym)
                entries.append((off, sym))
        entries.sort(key=lambda t: (t[0], t[1]))
        cur_off = 0
        for off, sym in entries:
            if off > cur_off:
                ws_lines.append(f".skip 0x{off - cur_off:x}")
                cur_off = off
            ws_lines.append(f".globl {sym}")
            ws_lines.append(f"{sym}:")
            ws_lines.append(f".size {sym}, 1")
        if tot > cur_off:
            ws_lines.append(f".skip 0x{tot - cur_off:x}")
        ws_lines.append(f".size {c_var}, 0x{tot:x}")
    ws_lines.append("")
    (out_dir / "psz_data_arenas_wasm.S").write_text("\n".join(ws_lines), encoding="utf-8")

    # ---- Emit port/generated/psz_data_mem_wasm.c ----
    # Freestanding wasm32 relocator + arena descriptor table (no libc required).
    wc_lines = [
        "/* Auto-generated by tools/port/gen_data_c.py — DO NOT HAND-EDIT.",
        " * Freestanding wasm32 arena table + internal vtable/data pointer patcher.",
        " */",
        "typedef unsigned char u8;",
        "typedef unsigned int u32;",
        "",
    ]
    for a in arenas:
        wc_lines.append(f"extern u8 {a['c_var']}[0x{a['total_size']:x}];")
    wc_lines.append("")
    for fn in ext_funcs:
        wc_lines.append(f"extern void {fn}(void);")
    wc_lines += [
        "",
        "typedef struct PszWasmArena {",
        "    u8 *buf;",
        "    u32 base;",
        "    u32 rom_size;",
        "    u32 total_size;",
        "    u32 ctor_start;",
        "    u32 ctor_end;",
        "} PszWasmArena;",
        "",
        "static const PszWasmArena k_wasm_arenas[] = {",
    ]
    for a in arenas:
        cs = a.get("ctor_start", 0)
        ce = a.get("ctor_end", 0)
        wc_lines.append(
            f"    {{ {a['c_var']}, 0x{a['base']:x}u, 0x{a['rom_size']:x}u, 0x{a['total_size']:x}u, 0x{cs:x}u, 0x{ce:x}u }},"
        )
    wc_lines += [
        "};",
        "",
        "u32 psz_port_arena_count(void) { return (u32)(sizeof(k_wasm_arenas) / sizeof(k_wasm_arenas[0])); }",
        "u32 psz_port_arena_ptr(u32 idx) { return (u32)(unsigned long)k_wasm_arenas[idx].buf; }",
        "u32 psz_port_arena_rom_size(u32 idx) { return k_wasm_arenas[idx].rom_size; }",
        "u32 psz_port_arena_total_size(u32 idx) { return k_wasm_arenas[idx].total_size; }",
        "",
        "static u8 g_ov_ctor_done[32];",
        "void psz_port_run_overlay_ctors(u32 ov_id) {",
        "    if (ov_id >= 32u || g_ov_ctor_done[ov_id]) return;",
        "    g_ov_ctor_done[ov_id] = 1;",
        "    const PszWasmArena *a = &k_wasm_arenas[ov_id + 1u];",
        "    if (a->ctor_start >= a->base && a->ctor_end > a->ctor_start) {",
        "        u32 off = a->ctor_start - a->base;",
        "        u32 end = a->ctor_end - a->base;",
        "        while (off + 4u <= end) {",
        "            u32 fn_idx = (u32)a->buf[off] | ((u32)a->buf[off+1] << 8) | ((u32)a->buf[off+2] << 16) | ((u32)a->buf[off+3] << 24);",
        "            if (fn_idx != 0u) {",
        "                void (*fn)(void) = (void (*)(void))(unsigned long)fn_idx;",
        "                fn();",
        "            }",
        "            off += 4u;",
        "        }",
        "    }",
        "}",
        "",
        "static inline void write_u32_unaligned(u8 *arena, u32 off, u32 val) {",
        "    arena[off + 0] = (u8)(val & 0xffu);",
        "    arena[off + 1] = (u8)((val >> 8) & 0xffu);",
        "    arena[off + 2] = (u8)((val >> 16) & 0xffu);",
        "    arena[off + 3] = (u8)((val >> 24) & 0xffu);",
        "}",
        "",
        "void psz_port_apply_relocs(void) {",
    ]
    for a in arenas:
        rlist = all_relocs[a["name"]]
        if not rlist:
            continue
        wc_lines.append(f"    /* {a['name']}: {len(rlist)} relocations */")
        for off, kind, sym, arg in rlist:
            if kind == "func":
                wc_lines.append(f"    write_u32_unaligned({a['c_var']}, 0x{off:x}u, (u32)(unsigned long)&{sym});")
            else:
                wc_lines.append(f"    write_u32_unaligned({a['c_var']}, 0x{off:x}u, (u32)(unsigned long)({sym} + 0x{arg:x}u));")
    wc_lines += [
        "}",
        "",
    ]
    (out_dir / "psz_data_mem_wasm.c").write_text("\n".join(wc_lines), encoding="utf-8")

    # ---- Emit port/generated/psz_data_manifest.json ----
    total_relocs = sum(len(v) for v in all_relocs.values())
    total_data_syms = len(arm9_syms) + sum(len(v) for v in ov_syms.values())
    # Deduplicate missing indirect funcs
    uniq_missing = {}
    for m in all_missing:
        k = (m["module"], m["target"])
        uniq_missing.setdefault(k, m)

    manifest = {
        "total_arenas": len(arenas),
        "total_arena_bytes": sum(a["total_size"] for a in arenas),
        "total_relocs": total_relocs,
        "unique_reloc_funcs": len(ext_funcs),
        "total_referenced_data_symbols": total_data_syms,
        "legacy_overlay_symbol_collisions": len(collisions),
        "missing_indirect_func_count": len(uniq_missing),
        "arenas": arenas,
        "missing_indirect_funcs": sorted(uniq_missing.values(), key=lambda x: (x["module"], x["target"])),
        "collision_sample": dict(list(collisions.items())[:20]),
    }
    (out_dir / "psz_data_manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

    print(f"Generated {out_dir}:")
    print(f"  Arenas: {len(arenas)} ({manifest['total_arena_bytes']:,} bytes total)")
    print(f"  Internal data/vtable relocations: {total_relocs:,} ({len(ext_funcs):,} unique functions)")
    print(f"  Referenced data symbols: {total_data_syms:,} (legacy ov collisions: {len(collisions)})")
    print(f"  Missing indirect entry-point funcs: {len(uniq_missing)}")


if __name__ == "__main__":
    main()
