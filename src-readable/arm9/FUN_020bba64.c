// FUN_020bba64 - readable. matched: src/arm9/FUN_020bba64.c
/* Begin asynchronous WM_Enable; set global wireless error state and return 0 on failure. */
#include <psz_engine_ext.h>

s32 Wireless_StartEnable(void)
{
    if (WM_Enable(EXT_TO_PTR(Wireless_OnEnableCb)) != WM_ERRCODE_OPERATING) {
        g_WirelessMgrExt_Data.state = WM_STATE_ERROR;
        return 0;
    }
    return 1;
}
