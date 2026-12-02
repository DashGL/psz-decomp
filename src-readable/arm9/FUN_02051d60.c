// FUN_02051d60 - readable. matched: src/arm9/FUN_02051d60.c
/* Dispatch a combat mode callback from g_CombatModeTable when mode_id is valid and changed. */
#include <psz_combat.h>

void CombatMode_InvokeCallback(s32 mode_id)
{
    CombatModeTable mode_tbl;
    CombatModeCallback handler;

    mode_tbl = g_CombatModeTable;
    if (mode_id != COMBAT_MODE_NONE && mode_id < COMBAT_MODE_COUNT && mode_id != g_CurrentCombatMode) {
        handler = mode_tbl.entries[mode_id];
        if (handler) {
            g_CurrentCombatMode = mode_id;
            handler();
        }
    }
}
