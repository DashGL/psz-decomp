// FUN_0208ef48 - readable. matched: src/arm9/FUN_0208ef48.c
/* Find an existing message table slot by key or load aligned resource data into a free slot. */
#include <psz_ui_v4.h>

s32 MsgTable_LoadOrFindSlot(MsgTableEntry **slots, const void *res_path, u32 key)
{
    s32 slot_idx = MsgTable_FindFreeOrDupSlot(slots, key);
    u32 loaded_size;
    s32 scan_idx;

    if (slot_idx == MSG_TABLE_DUPLICATE_KEY) {
        for (scan_idx = 0; scan_idx < MSG_TABLE_SLOT_COUNT; scan_idx++) {
            MsgTableEntry *entry = slots[scan_idx];

            if (!entry)
                continue;
            if (key != entry->key)
                continue;
            return entry->slot_id;
        }
    } else if (slot_idx >= 0) {
        loaded_size = 0;
        slots[slot_idx]->data = ResFile_LoadAligned(res_path, &loaded_size, MSG_TABLE_LOAD_ALIGN);
        if (slots[slot_idx]->data)
            return slot_idx;
    }
    return MSG_TABLE_SLOT_NONE;
}
