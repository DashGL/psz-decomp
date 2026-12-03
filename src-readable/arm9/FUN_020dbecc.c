// FUN_020dbecc - readable. matched: src/arm9/FUN_020dbecc.c
/* Step active channel scanning every 300 ms across channels up to 13 before finishing phase 3. */
#include "psz_upper_v8.h"

s32 DwcAc_PollActiveScan(DwcAcScanWork *scan)
{
    if (UPPER8_TICKS_TO_MS(Upper8_OsGetTick() - scan->scan_start_tick) >= DWC_AC_SCAN_INTERVAL_MS) {
        scan->scan_channel += 2;
        if (scan->scan_channel >= DWC_AC_CHANNEL_MAX)
            return DwcAc_FinishScanPhase(scan, 3);
        scan->scan_start_tick = Upper8_OsGetTick();
        DwcAc_StartWcmScan(g_DwcAcBroadcastBssid, g_DwcAcWildcardSsid, scan->scan_channel, DWC_AC_SCAN_FLAG_ACTIVE);
    }
    return 3;
}
