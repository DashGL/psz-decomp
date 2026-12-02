// FUN_0204ac48 - readable. matched: src/arm9/FUN_0204ac48.c
/* Reset both 10-entry slot ID tables on the global AuraFxMgr singleton to invalid (-1). */
#include <psz_combat.h>

void AuraFxMgr_ResetSlotTables(void)
{
    s32 slot_idx;

    if (g_AuraFxMgr) {
        for (slot_idx = 0; slot_idx < AURAFX_MGR_TABLE_SLOTS; slot_idx++) {
            g_AuraFxMgr->slot_a[slot_idx] = COMBAT_INVALID_INDEX;
            g_AuraFxMgr->slot_b[slot_idx] = COMBAT_INVALID_INDEX;
        }
    }
}
