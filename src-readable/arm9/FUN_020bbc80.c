// FUN_020bbc80 - readable. matched: src/arm9/FUN_020bbc80.c
/* Register the child data port callback with WM; set wireless error state on failure. */
#include <psz_engine_ext.h>

s32 Wireless_SetChildDataPort(void *port_arg)
{
    if (WM_SetPortCallback(EXT_TO_PTR(Wireless_OnChildPortCb), port_arg) != WM_ERRCODE_OPERATING) {
        g_WirelessMgrExt_G.state = WM_STATE_ERROR;
        return 0;
    }
    return 1;
}
