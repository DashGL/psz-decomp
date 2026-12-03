// FUN_020dc148 - readable. matched: src/arm9/FUN_020dc148.c
/* Choose the next scan phase after completing passive, active, or hotspot scanning and start WCM scan. */
#include "psz_upper_v9.h"

s32 DwcAc_AdvanceScanPhase(DwcAcWork *work, s32 phase)
{
    switch (phase) {
    case DWC_AC_STATE_SCAN_PASSIVE:
        if (work->found_ap_count || work->channel_mask) {
            if (DwcAc_SetupScanTargets(1))
                phase = DWC_AC_STATE_SCAN_ACTIVE;
            else
                phase = DwcAc_BeginHotspotScan(work);
        } else if (work->auth_scan.nib.hi < 1)
            phase = DwcAc_RestartPassiveScan(work);
        else
            phase = DWC_AC_STATE_SCAN_DONE;
        break;
    case DWC_AC_STATE_SCAN_ACTIVE:
        phase = DwcAc_BeginHotspotScan(work);
        break;
    case DWC_AC_STATE_SCAN_HOTSPOT:
        if (work->auth_scan.nib.hi < 1)
            phase = DwcAc_RestartPassiveScan(work);
        else
            phase = DWC_AC_STATE_SCAN_DONE;
        break;
    }
    DwcAc_StartWcmScan(phase);
    return phase;
}
