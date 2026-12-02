// FUN_020967f0 - readable. matched: src/arm9/FUN_020967f0.c
/* Scan an 8-byte-stride NPC slot table for a matching slot ID and return its index or active count. */
#include <psz_ui_v6.h>

s32 NpcSlotTable_FindIndex(NpcSlotTable *table, u32 target_slot)
{
    s32 entry_idx = 0;

    while (entry_idx < table->count && target_slot != table->entries[entry_idx].slot_id)
        entry_idx++;
    return entry_idx;
}
