// FUN_02068288 - readable. matched: src/arm9/FUN_02068288.c
/* Timer 1 alarm IRQ handler: dequeue the due OS alarm, invoke its callback, reschedule if periodic, and rearm. */
#include "psz_arm_tail_v1.h"

void OSi_AlarmHandler(void)
{
    u64 now;
    At1OsAlarm *alarm;

    AT1_REG_TM1CNT_H = 0;
    OS_DisableIrqMask(OS_IRQ_MASK_TIMER1);
    At1_SetDtcmIrqCheckFlag(OS_IRQ_MASK_TIMER1);
    now = OS_GetTick();
    alarm = g_OsAlarmQueue.head;
    if (!alarm)
        return;
    if (now < alarm->fire) {
        OSi_SetAlarmTimer(alarm);
        return;
    }
    {
        At1OsAlarm *next_alarm = alarm->next;
        g_OsAlarmQueue.head = next_alarm;
        if (!next_alarm)
            g_OsAlarmQueue.tail = 0;
        else
            next_alarm->prev = 0;
    }
    {
        At1OsAlarmHandler handler = alarm->handler;
        if (!alarm->period)
            alarm->handler = 0;
        if (handler)
            handler(alarm->arg);
        if (alarm->period) {
            alarm->handler = handler;
            OSi_InsertAlarm(alarm, 0);
        }
    }
    if (g_OsAlarmQueue.head)
        OSi_SetAlarmTimer(g_OsAlarmQueue.head);
}
