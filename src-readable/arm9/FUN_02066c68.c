// FUN_02066c68 - readable. matched: src/arm9/FUN_02066c68.c
/* Suspend the current thread for msec milliseconds using a stack-allocated OSAlarm. */
#include "psz_nitro_arm_v5.h"

void OS_Sleep(u32 msec)
{
    N5VOsThreadPtr cur_thread;
    OSAlarm sleep_alarm;
    OSIntrMode prev_irq;
    OS_CreateAlarm(&sleep_alarm);
    cur_thread = g_OsThreadSys.current_slot[0];
    prev_irq = OS_DisableInterrupts();
    cur_thread->alarm_for_sleep = &sleep_alarm;
    OS_SetAlarm(&sleep_alarm, (msec * OS_MSEC_TO_TICK_MUL) >> OS_MSEC_TO_TICK_SHIFT,
                OSi_SleepAlarmHandler, N5_PTR(&cur_thread));
    if (cur_thread)
        do { OS_SleepThread(0); } while (cur_thread);
    OS_RestoreInterrupts(prev_irq);
}
