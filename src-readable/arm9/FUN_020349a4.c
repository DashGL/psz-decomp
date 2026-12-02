// FUN_020349a4 - readable. matched: src/arm9/FUN_020349a4.c
/* Populate the 40-entry global land record table from the static land initialization pairs. */
#include <psz_stage_col.h>

void LandTable_RegisterDefaults(void)
{
    int entry_idx;
    for (entry_idx = 0; entry_idx < g_LandInitEntryCount; entry_idx++) {
        int slot_idx = g_LandInitEntries[entry_idx].slot_idx;
        if (slot_idx >= 0 && slot_idx < LAND_TABLE_SLOT_COUNT)
            g_LandRecordTable[slot_idx] = g_LandInitEntries[entry_idx].record;
    }
}
