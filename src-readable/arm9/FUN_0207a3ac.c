// FUN_0207a3ac - readable. matched: src/arm9/FUN_0207a3ac.c
/* Read a technique ID from the slot table, returning -1 if the indices are out of bounds. */
#include <psz_menu_sys.h>

s32 TechSlotTable_GetTechId(s32 bank_idx, s32 slot_idx)
{
    s32 tech_id = TECH_EFFECT_NONE;
    if (bank_idx >= 0 && bank_idx <= TECH_SLOT_BANK_MAX && slot_idx < TECH_SLOT_ENTRY_COUNT)
        tech_id = g_TechIdBanks[bank_idx].slots[slot_idx];
    return tech_id;
}
