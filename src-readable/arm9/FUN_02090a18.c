// FUN_02090a18 - readable. matched: src/arm9/FUN_02090a18.c
/* Return the HUD slot ID at slot_idx (< 4), or SUB_HUD_SLOT_NONE when out of range. */
#include <psz_msg_ui.h>

int SubHudSlot_GetId(SubHudSlotTable *table, int slot_idx)
{
    if (slot_idx < SUB_HUD_SLOT_COUNT)
        return table->slot_ids[slot_idx];
    return SUB_HUD_SLOT_NONE;
}
