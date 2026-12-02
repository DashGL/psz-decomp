// FUN_020bbd78 - readable. matched: src/arm9/FUN_020bbd78.c
/* Request WM shutdown: finish immediately if already idle/error, else disable WM asynchronously. */
#include <psz_engine_ext.h>

void Wireless_RequestShutdown(void)
{
    switch (g_WirelessMgrExt_DAT.state) {
    case WM_STATE_IDLE:
    case WM_STATE_ERROR:
        Wireless_Shutdown(1);
        return;
    }
    if (WM_Disable(Wireless_OnDisableCb) != WM_ERRCODE_OPERATING) {
        g_WirelessMgrExt_DAT.state = WM_STATE_ERROR;
        Wireless_Shutdown(0);
    }
}
