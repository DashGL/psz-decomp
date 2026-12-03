// FUN_020dce04 - readable. matched: src/arm9/FUN_020dce04.c
/* Populate a 16-slot output array with all scanned AP entries from the completed WCM scan. */
#include "psz_upper_v8.h"

s32 DwcBm_GetAllScanEntries(DwcBmScanEntry *entries)
{
    s32 slot_idx;
    s32 copy_idx;
    if (g_DwcBmWcmWork->state != DWC_BM_WCM_STATE_READY)
        return -1;
    Upper8_MiCpuFill8(entries, 0, DWC_BM_SCAN_ALL_BYTES);
    for (slot_idx = 0; slot_idx < DWC_BM_SCAN_MAX_ENTRIES; slot_idx++)
        entries[slot_idx].valid = 0;
    for (copy_idx = 0; copy_idx < g_DwcBmWcmWork->entry_count; copy_idx++) {
        if (DwcBm_GetScanEntry(copy_idx, &entries[copy_idx]) == -1)
            break;
    }
    return 0;
}
