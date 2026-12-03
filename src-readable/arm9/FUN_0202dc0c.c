// FUN_0202dc0c - readable. matched: src/arm9/FUN_0202dc0c.c
/* Start or update an asynchronous WCM AP scan via WM_StartScanEx under IRQ lock. */
#include "psz_nns_arm_v4.h"

s32 WCM_SearchAsync(const void *bssid, const u8 *ssid, u32 option)
{
    OSIntrMode irq_state = OS_DisableInterrupts();

    if (!g_WcmWork4) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    switch (g_WcmWork4->phase) {
    case WCM_PHASE_IDLE_TO_SEARCH:
        WCMi_InitScanParam(bssid, ssid, option);
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_PROGRESS_V4;
    case WCM_PHASE_SEARCHING_V4:
        WCMi_InitScanParam(bssid, ssid, option);
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_SUCCESS_V4;
    default:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    case WCM_PHASE_IDLE_V4:
        WCMi_InitScanParam(bssid, ssid, option);
        DC_InvalidateRange4(g_WcmWork4->scan_param_buf, g_WcmWork4->scan_param_buf_size);
        g_WcmWork4->scan_count++;
        switch (WM_StartScanEx4(WCMi_WmStartScanExCallback4, &g_WcmWork4->scan_param_buf)) {
        case WCM_WM_ERR_OPERATING:
            WCMi_SetPhase4(WCM_PHASE_IDLE_TO_SEARCH);
            g_WcmWork4->notify_id = WCM_NOTIFY_BEGIN_SEARCH;
            break;
        case WCM_WM_ERR_FIFO_ERROR:
            OS_RestoreInterrupts(irq_state);
            return WCM_RES_REJECT;
        case WCM_WM_ERR_ILLEGAL_STATE:
        default:
            WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
            OS_RestoreInterrupts(irq_state);
            return WCM_RES_FATAL_ERROR;
        }
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_ACCEPT_V4;
    }
}
