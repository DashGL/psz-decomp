// FUN_020db1f0 - readable. matched: src/arm9/FUN_020db1f0.c
/* Bubble an updated AP entry upward in the candidate list by descending RSSI score and clear the overflow slot. */
#include "psz_upper_v9.h"

void DwcAc_SortApByRssi(s32 entry_idx, DwcAcWork *work)
{
    DwcAcApStatus *status_arr = work->ap_status;
    s32 prev_idx;
    DwcAcBssEntry *bss_arr = work->bss_entries;
    DwcAcApStatus tmp_status;
    DwcAcBssEntry tmp_bss;
    prev_idx = entry_idx - 1;
    while (prev_idx >= 0) {
        if (status_arr[entry_idx].rssi_score < status_arr[prev_idx].rssi_score)
            break;
        MI_CpuCopy32(&status_arr[prev_idx], &tmp_status, DWC_AC_AP_STATUS_SIZE);
        MI_CpuCopy32(&status_arr[entry_idx], &status_arr[prev_idx], DWC_AC_AP_STATUS_SIZE);
        MI_CpuCopy32(&tmp_status, &status_arr[entry_idx], DWC_AC_AP_STATUS_SIZE);
        MI_CpuCopy32(&bss_arr[prev_idx], &tmp_bss, DWC_AC_BSS_ENTRY_SIZE);
        MI_CpuCopy32(&bss_arr[entry_idx], &bss_arr[prev_idx], DWC_AC_BSS_ENTRY_SIZE);
        MI_CpuCopy32(&tmp_bss, &bss_arr[entry_idx], DWC_AC_BSS_ENTRY_SIZE);
        entry_idx = prev_idx;
        prev_idx--;
    }
    Upper9_CpuFill32(0, &status_arr[DWC_AC_MAX_AP_LIST], DWC_AC_AP_STATUS_SIZE);
    Upper9_CpuFill32(0, &bss_arr[DWC_AC_MAX_AP_LIST], DWC_AC_BSS_ENTRY_SIZE);
}
