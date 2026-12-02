// FUN_02051c60 - readable. matched: src/arm9/FUN_02051c60.c
/* Reset the active combat mode index to COMBAT_MODE_NONE (-1). */
#include <psz_combat.h>

void CombatMode_ResetCurrent(void)
{
    g_CurrentCombatMode = COMBAT_MODE_NONE;
}
