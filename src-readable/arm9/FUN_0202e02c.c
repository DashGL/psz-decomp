// FUN_0202e02c - readable. matched: src/arm9/FUN_0202e02c.c
/* Asynchronously end WM DCF mode under IRQ lock to disconnect WCM back to IDLE phase. */
#include "psz_nns_arm_v4.h"

s32 WCM_DisconnectAsync(void)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    WcmWork4 *work = g_WcmWork4;

    if (!work) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    switch (work->phase) {
    case WCM_PHASE_DCF_TO_IDLE:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_PROGRESS_V4;
    case WCM_PHASE_IDLE_V4:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_SUCCESS_V4;
    default:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    case WCM_PHASE_DCF_ACTIVE_V4:
        if (work->reset_requested == 1) {
            WCMi_SetPhase4(WCM_PHASE_DCF_TO_IDLE);
            g_WcmWork4->notify_id = WCM_NOTIFY_DISCONNECT;
        } else {
            switch (WM_EndDCF4(NNS4_FN_PTR(WCMi_WmEndDcfCallback4))) {
            case WCM_WM_ERR_OPERATING:
                WCMi_SetPhase4(WCM_PHASE_DCF_TO_IDLE);
                g_WcmWork4->notify_id = WCM_NOTIFY_DISCONNECT;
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
        }
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_ACCEPT_V4;
    }
}
