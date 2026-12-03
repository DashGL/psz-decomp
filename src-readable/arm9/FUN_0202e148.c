// FUN_0202e148 - readable. matched: src/arm9/FUN_0202e148.c
/* Stop wireless operations asynchronously based on current WM state under IRQ lock. */
#include "psz_nns_arm_v4.h"

s32 WCM_TerminateAsync(void)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    u16 *wm_state;
    s32 wm_err;

    if (!g_WcmWork4Unk) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    switch (g_WcmWork4Unk->phase) {
    case WCM_PHASE_TERMINATING:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_PROGRESS_V4;
    case WCM_PHASE_WAIT:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_SUCCESS_V4;
    case WCM_PHASE_SEARCHING_V4:
        WCMi_SetPhase4(WCM_PHASE_TERMINATING);
        g_WcmWork4Unk->notify_id = WCM_NOTIFY_TERMINATE;
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_ACCEPT_V4;
    case WCM_PHASE_IDLE_V4:
    case WCM_PHASE_DCF_ACTIVE_V4:
    case WCM_PHASE_IRREGULAR:
        break;
    default:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    if (g_WcmWork4Unk->reset_requested == 1) {
        WCMi_SetPhase4(WCM_PHASE_TERMINATING);
        g_WcmWork4Unk->notify_id = WCM_NOTIFY_TERMINATE;
    } else {
        wm_state = WM_GetStatusBuf4();
        DC_InvalidateRange4(wm_state, 2);
        switch (*wm_state) {
        case WCM_WM_STATE_READY:
            wm_err = WM_End4();
            if (!wm_err) {
                WCMi_SetPhase4(WCM_PHASE_WAIT);
                g_WcmWork4Unk->notify_id = WCM_NOTIFY_NONE;
                OS_RestoreInterrupts(irq_state);
                return WCM_RES_SUCCESS_V4;
            }
            break;
        case WCM_WM_STATE_STOP:
            wm_err = WM_Disable4(WCMi_WmCommonCallback4);
            break;
        case WCM_WM_STATE_IDLE:
            wm_err = WM_PowerOff4(WCMi_WmCommonCallback4);
            break;
        default:
            g_WcmWork4Unk->reset_requested = 1;
            wm_err = WM_Reset4(WCMi_WmResetCallback4);
            break;
        }
        switch (wm_err) {
        case WCM_WM_ERR_OPERATING:
            WCMi_SetPhase4(WCM_PHASE_TERMINATING);
            g_WcmWork4Unk->notify_id = WCM_NOTIFY_TERMINATE;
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
