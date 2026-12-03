// FUN_0202e834 - readable. matched: src/arm9/FUN_0202e834.c
/* Transition the WCM state machine phase under IRQ lock, cancelling or arming the keep-alive alarm. */
#include "psz_nns_arm_v3.h"

void WCMi_SetPhase(s32 next_phase)
{
    OSIntrMode irq = OS_DisableInterrupts();
    WcmWork3 *work = g_WcmWorkV3;

    if (work->phase == WCM_PHASE_DCF_ACTIVE && next_phase != WCM_PHASE_DCF_ACTIVE)
        OS_CancelAlarm(work->keepalive_alarm);
    if (g_WcmWorkV3->phase != WCM_PHASE_FATAL)
        g_WcmWorkV3->phase = next_phase;
    if (next_phase == WCM_PHASE_DCF_ACTIVE)
        OS_SetAlarm(g_WcmWorkV3->keepalive_alarm, WCM_KEEPALIVE_TICKS, NNS3_FN_PTR(WCMi_KeepAliveAlarmHandler), 0);
    OS_RestoreInterrupts(irq);
}
