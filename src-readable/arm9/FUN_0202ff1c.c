// FUN_0202ff1c - readable. matched: src/arm9/FUN_0202ff1c.c
/* Copy a two-part DCF frame into the WCM send buffer, transmit via WM_SetDCFData, and wait. */
#include "psz_nns_arm_v4.h"

s32 WCMi_DcfSend(const void *dst_mac, const void *first_buf, s32 first_len, const void *second_buf, s32 second_len)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 total_bytes;
    WcmWork4 *work;

    if (!WCMi_GetSystemWork4()) {
        OS_RestoreInterrupts(irq_state);
        return WCM_DCF_ERR_NOT_INIT;
    }
    OS_LockMutex4(&g_WcmDcfMutex4);
    work = WCMi_GetSystemWork4();
    if (!work) {
        OS_UnlockMutex4(&g_WcmDcfMutex4);
        OS_RestoreInterrupts(irq_state);
        return WCM_DCF_ERR_NOT_INIT;
    }
    if (work->phase != WCM_PHASE_DCF_ACTIVE_V4 || work->reset_requested == 1) {
        OS_UnlockMutex4(&g_WcmDcfMutex4);
        OS_RestoreInterrupts(irq_state);
        return WCM_DCF_ERR_NOT_CONNECTED;
    }
    MI_CpuCopy8(first_buf, work->dcf_send_buf, first_len);
    if (second_len > 0)
        MI_CpuCopy8(second_buf, work->dcf_send_buf + first_len, second_len);
    total_bytes = first_len + second_len;
    switch (WM_SetDCFData4(NNS4_FN_PTR(WCMi_DcfSendDoneCallback4), dst_mac, work->dcf_send_buf, NNS4_U16(total_bytes))) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        OS_UnlockMutex4(&g_WcmDcfMutex4);
        OS_RestoreInterrupts(irq_state);
        return WCM_DCF_ERR_SEND_FAILED;
    case WCM_WM_ERR_OPERATING:
        OS_SleepThread4(&g_WcmDcfWaitQueue);
        switch (g_WcmDcfState.send_result) {
        case 0:
            break;
        case 1:
        default:
            OS_UnlockMutex4(&g_WcmDcfMutex4);
            OS_RestoreInterrupts(irq_state);
            return WCM_DCF_ERR_SEND_FAILED;
        }
        break;
    }
    OS_UnlockMutex4(&g_WcmDcfMutex4);
    OS_RestoreInterrupts(irq_state);
    return total_bytes;
}
