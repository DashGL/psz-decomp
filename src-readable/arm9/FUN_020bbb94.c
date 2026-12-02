// FUN_020bbb94 - readable. matched: src/arm9/FUN_020bbb94.c
/* Reset scan counters and begin scanning for local wireless parents via WM_StartScanEx. */
#include <psz_engine_ext.h>

s32 Wireless_StartScan(void)
{
    g_WirelessMgrExt_DAT.scan_count = 0;
    g_WirelessParentSel.selected_idx = WM_STATE_NONE_SELECTED;
    if (WM_StartScanEx(Wireless_OnScanCb, g_WirelessMgrExt_DAT.scan_buf) == WM_ERRCODE_OPERATING)
        return 1;
    return 0;
}
