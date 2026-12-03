// FUN_0202de28 - readable. matched: src/arm9/FUN_0202de28.c
/* Validate BSS/WEP parameters, configure WCM connection state, and start WM lifetime setup. */
#include "psz_nns_arm_v4.h"

s32 WCM_ConnectAsync(const WcmBssDesc4 *bss_desc, const WcmSecurityParam4 *wep_param, u32 option)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 wm_err;

    if (!g_WcmWork4Unk) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    switch (g_WcmWork4Unk->phase) {
    case WCM_PHASE_IDLE_V4:
        if (!bss_desc) {
            OS_RestoreInterrupts(irq_state);
            return WCM_RES_FAILURE_V4;
        }
        if (bss_desc->game_info_len) {
            OS_RestoreInterrupts(irq_state);
            return WCM_RES_FAILURE_V4;
        }
        if (wep_param) {
            if (wep_param->mode >= 4 || wep_param->key_id >= 4) {
                OS_RestoreInterrupts(irq_state);
                return WCM_RES_FAILURE_V4;
            }
            g_WcmWork4Unk->wep_mode = wep_param->mode;
            g_WcmWork4Unk->wep_key_id = wep_param->key_id;
            if (!g_WcmWork4Unk->wep_mode)
                MI_CpuFill8(g_WcmWork4Unk->wep_key_buf, 0, WCM_WEP_KEY_BYTES);
            else
                MI_CpuCopy8(wep_param->key_data, g_WcmWork4Unk->wep_key_buf, WCM_WEP_KEY_BYTES);
        } else
            MI_CpuFill8(g_WcmWork4Unk->wep_key_buf, 0, WCM_WEP_BLOCK_BYTES);
        MI_CpuCopy8(bss_desc, g_WcmWork4Unk->bss_desc, WCM_BSS_DESC_BYTES);
        g_WcmWork4Unk->bss_rate_mask = g_WcmWork4Unk->bss_rate_set | 3;
        WCM_UpdateOption(option);
        break;
    case WCM_PHASE_IDLE_TO_DCF:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_PROGRESS_V4;
    case WCM_PHASE_DCF_ACTIVE_V4:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_SUCCESS_V4;
    default:
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    wm_err = WM_SetLifeTime4(WCMi_WmCommonCallback4, WCM_WM_LIFETIME_NONE, WCM_WM_LIFETIME_DEFAULT_FRAME,
                             WCM_WM_LIFETIME_NONE, WCM_WM_LIFETIME_NONE);
    switch (wm_err) {
    case WCM_WM_ERR_OPERATING:
        WCMi_SetPhase4(WCM_PHASE_IDLE_TO_DCF);
        g_WcmWork4Unk->notify_id = WCM_NOTIFY_CONNECT;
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
