// FUN_0202d788 - readable. matched: src/arm9/FUN_0202d788.c
/* Validate the WCM work buffer, initialize WCM state fields, DCF, and OS tick/alarm subsystems. */
#include "psz_nns_arm_v4.h"

s32 WCM_Init(WcmWork4 *work_buf, u32 work_size)
{
    OSIntrMode irq_state = OS_DisableInterrupts();

    if (g_WcmWork4) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    if (!work_buf) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    if (NNS4_IS_MISALIGNED_32(work_buf)) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_FAILURE_V4;
    }
    if (work_size < WCM_WORK_MIN_SIZE) {
        OS_RestoreInterrupts(irq_state);
        return WCM_RES_NOT_ENOUGH_MEM;
    }
    g_WcmWork4 = work_buf;
    work_buf->phase = WCM_PHASE_WAIT;
    g_WcmWork4->notify_id = WCM_NOTIFY_NONE;
    g_WcmWork4->max_scan_time = 0;
    g_WcmWork4->ap_list_locked = 0;
    g_WcmWork4->reset_requested = 0;
    g_WcmWork4->auth_id = 0;
    g_WcmWork4->keepalive_count = 0;
    WCMi_ResetChannelMask4();
    WCMi_DcfInit4();
    if (!OS_IsTickAvailable4())
        OS_InitTick4();
    if (!OS_IsAlarmAvailable4())
        OS_InitAlarm4();
    OS_CreateAlarm4(g_WcmWork4->keepalive_alarm);
    OS_RestoreInterrupts(irq_state);
    return WCM_RES_SUCCESS_V4;
}
