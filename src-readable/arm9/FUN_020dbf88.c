// FUN_020dbf88 - readable. matched: src/arm9/FUN_020dbf88.c
/* Advance the active probe scan across discovered APs on timeout or reply, then transition when finished. */
#include "psz_upper_v9.h"

s32 DwcAc_StepActiveScan(DwcAcWork *work)
{
    u64 now_tick = Upper9_OsGetTick();
    if (UPPER9_TICKS_TO_MS(now_tick - work->scan_start_tick) >= DWC_AC_SCAN_TIMEOUT_MS ||
        work->ap_status[work->cur_scan_idx].flags.bits.hi == 1) {
        work->ap_status[work->cur_scan_idx].flags.bits.hi = 1;
        while (work->cur_scan_idx < work->found_ap_count) {
            if (work->ap_status[work->cur_scan_idx].flags.bits.hi == 0)
                break;
            work->cur_scan_idx++;
        }
        if (work->found_ap_count <= work->cur_scan_idx) {
            work->cur_scan_idx = 0;
            return DwcAc_AdvanceScanPhase(work, DWC_AC_STATE_SCAN_ACTIVE);
        }
        work->scan_start_tick = Upper9_OsGetTick();
        {
            s32 ap_idx = work->cur_scan_idx;
            DwcAc_SetScanParam(work->bss_entries[ap_idx].bssid, work->bss_entries[ap_idx].ssid,
                               work->bss_entries[ap_idx].channel - 1, DWC_AC_SCAN_MODE_ACTIVE);
        }
    }
    return DWC_AC_STATE_SCAN_ACTIVE;
}
