// FUN_020c4758 - readable. matched: src/arm9/FUN_020c4758.c
/* Append count save-slot entries to the slot table, reserving 8 header bytes per slot. */
#include <psz_engine_v3.h>

void SaveCardMgr_AppendSlotLayouts(SaveCardManager *mgr, const u32 *payload_sizes, s32 count, u32 *cursor_offset)
{
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < count; ++entry_idx) {
        SaveSlotEntry *slot = &mgr->slot_table[mgr->slot_count];
        slot->offset = *cursor_offset;
        slot->size = payload_sizes[entry_idx] + SAVE_SLOT_HDR_BYTES;
        *cursor_offset += slot->size;
        ++mgr->slot_count;
    }
}
