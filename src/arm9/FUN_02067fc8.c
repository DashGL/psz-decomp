// FUN_02067fc8 @ 0x02067fc8 (0x10, arm) - auto-matched by tools/templates.py [global_getter] (2026-08-28), verified via tools/match.py (word compare + verify_relocs).
// flags: -noThumb
extern unsigned short DAT_021184e4[];
#define G DAT_021184e4
int FUN_02067fc8(void)
{
    return G[0];
}
