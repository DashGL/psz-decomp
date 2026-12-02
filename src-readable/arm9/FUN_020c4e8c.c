// FUN_020c4e8c - readable. matched: src/arm9/FUN_020c4e8c.c
/* Look up the cartridge byte offset and total byte size of a valid save slot index. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_GetSlotBounds(SaveCardManager *mgr, s32 slot_idx, u32 *out_offset, u32 *out_size)
{
    if (slot_idx < 0 || slot_idx >= mgr->slot_count) {
        mgr->last_error = SAVE_ERR_BAD_SLOT;
        return 0;
    }
    {
        SaveSlotEntry *slot = &mgr->slot_table[slot_idx];
        *out_offset = slot->offset;
        *out_size = slot->size;
    }
    return 1;
}
