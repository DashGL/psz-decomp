// FUN_0202f39c - readable. matched: src/arm9/FUN_0202f39c.c
/* Handle WM StartDCF callback events: transition to DCF_ACTIVE, dispatch RX frames, or fail. */
#include "psz_nns_arm_v4.h"

void WCMi_WmStartDcfCallback(const WcmWmEvent4 *event)
{
    switch (event->err_code) {
    case WCM_WM_ERR_SUCCESS:
        switch (event->state) {
        case WCM_WM_DCF_STATE_START:
            if (g_WcmWork4->phase == WCM_PHASE_IRREGULAR) {
                WCMi_SetPhase4(WCM_PHASE_IDLE_TO_DCF);
                WCMi_RequestReset4();
            } else {
                WCMi_SetPhase4(WCM_PHASE_DCF_ACTIVE_V4);
                WCMi_NotifyAsyncResult4(WCM_RES_SUCCESS_V4, g_WcmWork4->bss_desc, 0, WCM_NOTIFY_CODE_DCF_START_OK);
            }
            break;
        case WCM_WM_DCF_STATE_RECV:
            WCMi_UpdateLinkLevel4(NNS4_WCM_RSSI_BYTE(event->recv_buf));
            DC_InvalidateRange4(event->recv_buf, WCM_DCF_RECV_CACHE_BYTES);
            WCMi_DcfRecvCallback4(event->recv_buf);
            break;
        default:
            WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
            WCMi_NotifyAsyncResult4(WCM_RES_FATAL_ERROR, g_WcmWork4->bss_desc, event->state, WCM_NOTIFY_CODE_DCF_BAD_STATE);
            break;
        }
        break;
    case WCM_WM_ERR_WM_DISABLE:
    default:
        WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
        WCMi_NotifyAsyncResult4(WCM_RES_FATAL_ERROR, g_WcmWork4->bss_desc, 0, WCM_NOTIFY_CODE_DCF_BAD_ERR);
        break;
    }
}
