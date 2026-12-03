// FUN_02067fe8 - readable. matched: src/arm9/FUN_02067fe8.c
/* Insert an OS alarm into the tick-ordered doubly linked alarm queue and reprogram hardware timer if earliest. */
#include "psz_arm_tail_v1.h"

void OSi_InsertAlarm(At1OsAlarm *alarm, u64 fire_tick)
{
    At1OsAlarm *cursor;

    if (alarm->period > 0) {
        u64 now = OS_GetTick();
        fire_tick = alarm->start;
        if (fire_tick < now)
            fire_tick += alarm->period * ((now - fire_tick) / alarm->period + 1);
    }

    alarm->fire = fire_tick;
    for (cursor = g_OsAlarmQueue.head; cursor; cursor = cursor->next) {
        if (AT1_S64(fire_tick - cursor->fire) < 0) {
            alarm->prev = cursor->prev;
            cursor->prev = alarm;
            alarm->next = cursor;
            if (alarm->prev)
                alarm->prev->next = alarm;
            else {
                g_OsAlarmQueue.head = alarm;
                OSi_SetAlarmTimer(alarm);
            }
            return;
        }
    }

    alarm->next = 0;
    {
        At1OsAlarm *prev_tail = g_OsAlarmQueue.tail;
        g_OsAlarmQueue.tail = alarm;
        alarm->prev = prev_tail;
        if (prev_tail)
            prev_tail->next = alarm;
        else {
            g_OsAlarmQueue.head = g_OsAlarmQueue.tail = alarm;
            OSi_SetAlarmTimer(alarm);
        }
    }
}
