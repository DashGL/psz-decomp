// FUN_02051c38 - readable. matched: src/arm9/FUN_02051c38.c
/* Read a word from the 8-entry combat mode slot table for a valid index, or return 0. */
#include <psz_gameplay_v2.h>

u32 CombatMode_GetSlotValue(CombatModeMgr *mode_mgr, s32 slot_idx)
{
    CombatModeSlotTable *slot_tbl = mode_mgr->slots;
    if (slot_tbl && slot_idx >= 0 && slot_idx < COMBAT_MODE_SLOT_COUNT)
        return slot_tbl->values[slot_idx];
    return 0;
}
