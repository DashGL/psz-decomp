// FUN_020b74f0 - readable. matched: src/arm9/FUN_020b74f0.c
/* Initialize an action-slot table header and construct then reset all 20 slot entries. */
#include <psz_engine_v4.h>

ActionSlotTable *ActionSlotTable_Ctor(ActionSlotTable *table)
{
    ActionSlotEntry *entry;
    s32 slot_idx;

    table->active = 0;
    table->selected_idx = ACTION_SLOT_NONE;
    table->count = 0;
    entry = table->entries;
    do {
        ActionSlotEntry_Ctor(entry);
        entry++;
    } while (entry < table->entries + ACTION_SLOT_COUNT);
    for (slot_idx = 0; slot_idx < ACTION_SLOT_COUNT; slot_idx++)
        ActionSlotEntry_Reset(&table->entries[slot_idx]);
    return table;
}
