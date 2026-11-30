// FUN_02067d94 @ 0x02067d94 (0x10, arm) - auto-matched by tools/templates.py [global_getter] (2026-08-28), verified via tools/match.py (word compare + verify_relocs).
// flags: -noThumb
extern unsigned short DAT_021184d4[];
#define G DAT_021184d4
int FUN_02067d94(void)
{
    return G[0];
}
