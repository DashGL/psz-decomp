// FUN_0202e8cc - readable. matched: src/arm9/FUN_0202e8cc.c
/* Cancel and re-arm the WCM DCF keep-alive OS alarm while in DCF phase under IRQ lock. */
#include <psz_nns_arm_v2.h>

void WCMi_ResetKeepAliveAlarm(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();

    OS_CancelAlarm(g_WcmWork->keepalive_alarm);
    if (g_WcmWork->phase == WCM_PHASE_DCF)
        OS_SetAlarm(g_WcmWork->keepalive_alarm, WCM_KEEPALIVE_ALARM_TICKS, 0,
                    NNS2_FN_PTR(WCMi_KeepAliveAlarmHandler), 0);
    OS_RestoreInterrupts(saved_irq);
}
