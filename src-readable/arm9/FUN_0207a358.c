// FUN_0207a358 - readable. matched: src/arm9/FUN_0207a358.c
/* Write the primary technique ID and level for slot 0 of the given technique bank. */
#include <psz_menu_sys.h>

void TechSlotTable_SetPrimary(s32 bank_idx, u32 tech_id, u32 tech_level)
{
    if (bank_idx >= 0 && bank_idx <= TECH_SLOT_BANK_MAX) {
        g_TechIdBanks[bank_idx].slots[0] = tech_id;
        g_TechLevelBanks[bank_idx].slots[0] = tech_level;
    }
}
