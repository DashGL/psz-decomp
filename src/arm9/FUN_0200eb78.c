// FUN_0200eb78 @ 0x0200eb78 (0x10, arm) - auto-matched by tools/templates.py [global_getter] (2026-08-28), verified via tools/match.py (word compare + verify_relocs).
// flags: -noThumb
extern int DAT_02102874[];
#define G DAT_02102874
int FUN_0200eb78(void)
{
    return G[0];
}
