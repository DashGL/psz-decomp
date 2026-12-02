// FUN_0207a378 - readable. matched: src/arm9/FUN_0207a378.c
/* Copy five technique IDs and levels into the specified technique slot bank. */
#include <psz_menu_sys.h>

void TechSlotTable_CopyBank(s32 bank_idx, const s32 *tech_ids, const s8 *tech_levels)
{
    s32 slot_idx;
    if (bank_idx < 0 || bank_idx > TECH_SLOT_BANK_MAX)
        return;
    for (slot_idx = 0; slot_idx < TECH_SLOT_ENTRY_COUNT; slot_idx++) {
        g_TechIdBanks[bank_idx].slots[slot_idx] = tech_ids[slot_idx];
        g_TechLevelBanks[bank_idx].slots[slot_idx] = tech_levels[slot_idx];
    }
}
