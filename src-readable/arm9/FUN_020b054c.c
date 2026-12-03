// FUN_020b054c - readable. matched: src/arm9/FUN_020b054c.c
/* Activate an inactive slot table entry within bounds, marking its flag bit and returning 1 on success. */
#include "psz_game_v8.h"

u32 SlotTable_ActivateEntry(G8SlotTable *tbl, s32 entry_idx)
{
    if (entry_idx >= 0 && entry_idx < tbl->entry_count) {
        u32 state = G8_SLOT_ENTRY_STATE(tbl, entry_idx);
        if (!state) {
            G8SlotTable_Prepare(tbl, state);
            G8_SLOT_FLAG_REF(tbl, entry_idx) |= G8_SLOT_FLAG_ACTIVE;
            return 1;
        }
    }
    return 0;
}
