// FUN_020dcd94 - readable. matched: src/arm9/FUN_020dcd94.c
/* Copy a single scanned AP entry's link level and 112-byte BSS payload out of WCM work. */
#include "psz_upper_v8.h"

s32 DwcBm_GetScanEntry(s32 entry_idx, DwcBmScanEntry *out_entry)
{
    if (g_DwcBmWcmWork->state != DWC_BM_WCM_STATE_READY)
        return -1;
    if (entry_idx < 0 || entry_idx >= g_DwcBmWcmWork->entry_count)
        return -1;
    Upper8_MiCpuFill8(out_entry, 0, DWC_BM_SCAN_ENTRY_SIZE);
    out_entry->valid = 1;
    out_entry->link_level = g_DwcBmWcmWork->link_levels[entry_idx];
    Upper8_MiCpuCopy8(g_DwcBmWcmWork->bss_entries[entry_idx], out_entry->bss_data, DWC_BM_SCAN_BSS_SIZE);
    return 0;
}
