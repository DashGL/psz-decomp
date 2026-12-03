// FUN_020dbddc - readable. matched: src/arm9/FUN_020dbddc.c
/* Timestamp scan start and configure WCM scan parameters for passive, active, or hotspot scan phases. */
#include "psz_upper_v9.h"

void DwcAc_StartWcmScan(s32 scan_phase)
{
    DwcAcWork *work = DwcAc_GetWork(DWC_AC_WORK_MASK_SCAN);
    u64 now_tick;
    switch (scan_phase) {
    case DWC_AC_STATE_SCAN_PASSIVE:
        now_tick = Upper9_OsGetTick();
        work->scan_start_tick = now_tick;
        DwcAc_SetScanParam(g_DwcAcWildcardBssid, g_DwcAcEmptySsid, work->cur_channel, DWC_AC_SCAN_MODE_PASSIVE);
        break;
    case DWC_AC_STATE_SCAN_ACTIVE:
        now_tick = Upper9_OsGetTick();
        work->scan_start_tick = now_tick;
        {
            s32 ap_idx = work->cur_scan_idx;
            DwcAc_SetScanParam(work->bss_entries[ap_idx].bssid, work->bss_entries[ap_idx].ssid,
                               work->bss_entries[ap_idx].channel - 1, DWC_AC_SCAN_MODE_ACTIVE);
        }
        break;
    case DWC_AC_STATE_SCAN_HOTSPOT:
        now_tick = Upper9_OsGetTick();
        work->scan_start_tick = now_tick;
        {
            s32 target_idx = work->cur_scan_idx;
            DwcAc_SetScanParam(g_DwcAcWildcardBssid, work->scan_targets[target_idx].ssid,
                               work->cur_channel, DWC_AC_SCAN_MODE_ACTIVE);
        }
        break;
    }
}
