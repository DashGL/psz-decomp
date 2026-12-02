// FUN_020bbd10 - readable. matched: src/arm9/FUN_020bbd10.c
/* Clear WM indication callback and either end WM immediately or begin asynchronous power-off. */
#include <psz_engine_ext.h>

void Wireless_Shutdown(s32 immediate)
{
    WM_SetIndCallback(WM_NOTIFY_PARAM_RESET, 0, 0);
    switch (g_WirelessMgrExt_D.state) {
    case WM_STATE_IDLE:
    case WM_STATE_ERROR:
        if (immediate == 1) {
            if (WM_End() == 0)
                Wireless_FreeBuffers();
        } else {
            switch (WM_PowerOff(EXT_TO_PTR(Wireless_OnPowerOffCb))) {
            case WM_ERRCODE_OPERATING:
                return;
            }
        }
        break;
    }
}
