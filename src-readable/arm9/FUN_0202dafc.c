// FUN_0202dafc - readable. matched: src/arm9/FUN_0202dafc.c
/* Asynchronously power off WM to transition WCM from IDLE phase back to WAIT phase. */
#include "psz_nns_arm_v4.h"

s32 WCM_CleanupAsync(void)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    WcmWork4 *work = g_WcmWork4;

    if (!work) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    switch (work->phase) {
    case WCM_PHASE_IDLE_TO_WAIT:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_PROGRESS_V4;
    case WCM_PHASE_WAIT:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_SUCCESS_V4;
    default:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    case WCM_PHASE_IDLE_V4:
        switch (WM_PowerOff4(k_WcmWmCommonCallbackSym)) {
        case WCM_WM_ERR_OPERATING:
            WCMi_SetPhase4(WCM_PHASE_IDLE_TO_WAIT);
            g_WcmWork4->notify_id = WCM_NOTIFY_CLEANUP;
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
