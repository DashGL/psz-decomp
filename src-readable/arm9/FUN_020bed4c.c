// FUN_020bed4c - readable. matched: src/arm9/FUN_020bed4c.c
/* Scan the 100-slot collision handle table round-robin for a free slot and allocate a handle. */
#include <psz_engine_v5.h>

s32 Col2D_AllocHandle(Col2dHandleTable *table)
{
    Col2dSlot *cur_slot;
    s32 start_idx;
    s32 out_handle = COL2D_HANDLE_INVALID;

    start_idx = table->next_slot_idx;
    cur_slot = &table->slots[start_idx];
    do {
        u32 slot_free = (cur_slot->payload == 0);

        if (slot_free) {
            cur_slot->generation++;
            out_handle = table->next_slot_idx | (ENG5_U32_VAL(cur_slot->generation) << 16);
        }
        table->next_slot_idx++;
        cur_slot++;
        if (table->next_slot_idx >= COL2D_SLOT_CAPACITY) {
            table->next_slot_idx = 0;
            cur_slot = &table->slots[0];
        }
    } while (out_handle == COL2D_HANDLE_INVALID && table->next_slot_idx != start_idx);
    return out_handle;
}
