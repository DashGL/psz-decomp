// FUN_020dc264 - readable. matched: src/arm9/FUN_020dc264.c
/* Check whether found APs allow advancing to connect, or retry/fail the wireless scan. */
#include "psz_upper_v5.h"

s32 DwcAc_CheckScanComplete(DwcAcScanWork *scan_work)
{
    if (scan_work->found_ap_mask && DwcAc_AdvanceScanStep(2)) {
        scan_work->scan_channel = DwcAc_SelectNextChannel(0);
        return DWC_AC_STATE_SCAN_FOUND;
    }
    if (scan_work->retry_count < 1)
        return DwcAc_AdvanceScanRetry(scan_work);
    return DWC_AC_STATE_SCAN_FAILED;
}
