// FUN_020c2438 - readable. matched: src/arm9/FUN_020c2438.c
/* Claim the first free slot in an 8-entry resource table and bind its handle. */
#include "psz_upper_v2.h"

s32 UpperRes_AllocTableSlot(UpperResSlotTable *table, u32 arg_a, u32 arg_b, u32 owner_arg)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < UPPER_RES_TABLE_SLOTS; slot_idx++) {
        UpperResSlotEntry *entry = table->slots[slot_idx];
        if (entry->slot_id == UPPER_RES_SLOT_FREE) {
            entry->slot_id = slot_idx;
            entry->owner_arg = owner_arg;
            entry->handle = UpperRes_BindSlot(table, entry->resource_ptr, owner_arg, arg_a, arg_b);
            entry->flag_a = 1;
            entry->flag_b = 1;
            entry->flag_c = 1;
            return slot_idx;
        }
    }
    return -1;
}
