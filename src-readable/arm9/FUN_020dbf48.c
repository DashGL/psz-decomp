// FUN_020dbf48 - readable. matched: src/arm9/FUN_020dbf48.c
/* Clear scan-done state, increment the scan retry nibble, and restart scanning on channel 1. */
#include "psz_upper_v5.h"

s32 DwcAc_AdvanceScanRetry(DwcAcScanWork *scan_work)
{
    scan_work->scan_done_flag = 0;
    scan_work->retry_count++;
    DwcAc_AdvanceScanStep(0);
    scan_work->scan_channel = 1;
    return DWC_AC_STATE_SCAN_INIT;
}
