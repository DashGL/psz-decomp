// FUN_020dbe88 - readable. matched: src/arm9/FUN_020dbe88.c
/* Record scan timestamps, reset scan channel to 0, and initiate a broadcast WM scan. */
#include "psz_upper_v5.h"

s32 DwcAc_StartChannelScan(DwcAcScanWork *scan_work)
{
    u64 now_tick = Upper5_OsGetTick();
    scan_work->scan_tick_lo = UPPER5_LO32(now_tick);
    scan_work->scan_tick_hi = UPPER5_HI32(now_tick);
    scan_work->scan_channel = 0;
    now_tick = Upper5_OsGetTick();
    scan_work->scan_tick_lo = UPPER5_LO32(now_tick);
    scan_work->scan_tick_hi = UPPER5_HI32(now_tick);
    DwcAc_SetWmChannelMask(&g_DwcAcBroadcastMac, &g_DwcAcWildcardSsid, scan_work->scan_channel, DWC_AC_CHANNEL_SCAN_FLAG);
    return DWC_AC_STATE_SCAN_INIT;
}
