// FUN_0209ad54 - readable. matched: src/arm9/FUN_0209ad54.c
/* Evaluate each entry in a WorldEventTable and flag entries whose condition succeeds. */
#include <psz_world_fx.h>

void WorldEventTable_Evaluate(WorldEventTable *table)
{
    s32 total_entries = table->entry_count;
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < total_entries; entry_idx++) {
        WorldEventEntry *cur_entry = &table->entries[entry_idx];

        if (WorldEventTable_CheckEntry(table->ctx, cur_entry->event_id, &cur_entry->out_val))
            cur_entry->triggered = 1;
    }
}
