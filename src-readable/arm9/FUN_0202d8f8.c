// FUN_0202d8f8 - readable. matched: src/arm9/FUN_0202d8f8.c
/* Initialize WM, verify allowed channels, set indication hook, and enable WM asynchronously. */
#include "psz_nns_arm_v4.h"

s32 WCM_StartupAsync(const WcmConfig4 *cfg, s32 notify_cb)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 wm_err;

    if (!g_WcmWork4Unk) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    switch (g_WcmWork4Unk->phase) {
    case WCM_PHASE_WAIT:
        WCMi_InitConfig(cfg, notify_cb);
        break;
    case WCM_PHASE_WAIT_TO_IDLE:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_PROGRESS_V4;
    case WCM_PHASE_IDLE_V4:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_SUCCESS_V4;
    default:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    wm_err = WM_Init4(g_WcmWork4Unk, NNS4_U16(g_WcmWork4Unk->dmano));
    switch (wm_err) {
    case WCM_WM_ERR_SUCCESS:
        break;
    case WCM_WM_ERR_ILLEGAL_STATE:
        WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FATAL_ERROR;
    case WCM_WM_ERR_WM_DISABLE:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_WMDISABLE;
    case WCM_WM_ERR_INVALID_PARAM:
    default:
        WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FATAL_ERROR;
    }
    if (!WM_GetAllowedChannel4()) {
        if (WM_End4()) {
            WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
            OS_RestoreInterrupts(irq_state);
            return WCM_RES_FATAL_ERROR;
        }
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_WMDISABLE;
    }
    if (WM_SetIndCallback4(WCMi_HandleWmIndication4)) {
        WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FATAL_ERROR;
    }
    wm_err = WM_Enable4(WCMi_WmCommonCallback4);
    switch (wm_err) {
    case WCM_WM_ERR_OPERATING:
        WCMi_SetPhase4(WCM_PHASE_WAIT_TO_IDLE);
        g_WcmWork4Unk->notify_id = WCM_NOTIFY_STARTUP;
        break;
    case WCM_WM_ERR_FIFO_ERROR:
        WCMi_SetPhase4(WCM_PHASE_IRREGULAR);
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    case WCM_WM_ERR_ILLEGAL_STATE:
    default:
        WCMi_SetPhase4(WCM_PHASE_FATAL_V4);
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FATAL_ERROR;
    }
    OS_RestoreInterrupts(irq_state);
    return WCM_RES_ACCEPT_V4;
}
