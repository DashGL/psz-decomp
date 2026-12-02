// FUN_020b42c0 - readable. matched: src/arm9/FUN_020b42c0.c
/* Clear all 50 zone table item records, reset saved positions to zero, release drops, and reset counters. */
#include <psz_ui_v3.h>

void ZoneTable_ResetAll(void)
{
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < ZONE_TABLE_ENTRY_COUNT; entry_idx++) {
        ZoneTableEntry *entry = &g_ZoneTableEntries[entry_idx];

        BattleItemEntry_Clear(entry->item_desc);
        entry->saved_pos = g_ZeroVecFx32;
        if (entry->drop_fx) {
            VirtualObj_InvokeDtor(entry->drop_fx);
            entry->drop_fx = 0;
        }
    }
    g_ZoneMgrState.entry_count = 0;
    g_ZoneMgrState.active = 0;
}
