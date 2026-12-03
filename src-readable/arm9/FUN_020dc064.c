// FUN_020dc064 - readable. matched: src/arm9/FUN_020dc064.c
/* Advance the hotspot SSID probe scan across targets and channels until all channels are exhausted. */
#include "psz_upper_v9.h"

s32 DwcAc_StepHotspotScan(DwcAcWork *work)
{
    u64 now_tick = Upper9_OsGetTick();
    if (UPPER9_TICKS_TO_MS(now_tick - work->scan_start_tick) >= DWC_AC_SCAN_TIMEOUT_MS ||
        work->scan_targets[work->cur_scan_idx].flags.nib.lo == 1) {
        work->scan_targets[work->cur_scan_idx].flags.nib.lo = 0;
        work->cur_scan_idx++;
        if (work->target_count <= work->cur_scan_idx) {
            work->retry_step++;
            work->cur_scan_idx = 0;
            work->cur_channel = DwcAc_NextScanChannel(work->retry_step);
        }
        if (work->cur_channel < 0) {
            work->retry_step = 0;
            return DwcAc_AdvanceScanPhase(work, DWC_AC_STATE_SCAN_HOTSPOT);
        }
        work->scan_start_tick = Upper9_OsGetTick();
        DwcAc_SetScanParam(g_DwcAcWildcardBssid, work->scan_targets[work->cur_scan_idx].ssid,
                           work->cur_channel, DWC_AC_SCAN_MODE_ACTIVE);
    }
    return DWC_AC_STATE_SCAN_HOTSPOT;
}
