// FUN_0207a3d0 - readable. matched: src/arm9/FUN_0207a3d0.c
/* Read a technique level from the slot table, returning 0 if the indices are out of bounds. */
#include <psz_menu_sys.h>

u32 TechSlotTable_GetTechLevel(s32 bank_idx, s32 slot_idx)
{
    u32 tech_level = 0;
    if (bank_idx >= 0 && bank_idx <= TECH_SLOT_BANK_MAX && slot_idx < TECH_SLOT_ENTRY_COUNT)
        tech_level = g_TechLevelBanks[bank_idx].slots[slot_idx];
    return tech_level;
}
