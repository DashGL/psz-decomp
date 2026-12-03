// FUN_020681f0 - readable. matched: src/arm9/FUN_020681f0.c
/* Unlink an active OSAlarm from the alarm queue and reprogram Timer 1 if the head alarm changed. */
#include "psz_nitro_arm_v5.h"

void OS_CancelAlarm(OSAlarm *alarm)
{
    OSAlarm *next_alarm;
    OSAlarm *prev_alarm;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (!alarm->handler) {
        OS_RestoreInterrupts(prev_irq);
        return;
    }
    next_alarm = alarm->next;
    if (!next_alarm)
        g_OsAlarmQueue.tail = alarm->prev;
    else
        next_alarm->prev = alarm->prev;
    prev_alarm = alarm->prev;
    if (prev_alarm)
        prev_alarm->next = next_alarm;
    else {
        g_OsAlarmQueue.head = next_alarm;
        if (next_alarm)
            OSi_SetTimer(next_alarm);
    }
    alarm->handler = 0;
    alarm->period_lo = 0;
    alarm->period_hi = 0;
    OS_RestoreInterrupts(prev_irq);
}
