// FUN_02068180 - readable. matched: src/arm9/FUN_02068180.c
/* Schedule a periodic OSAlarm with explicit start tick and repeat period. */
#include <psz_nitro_arm_v2.h>

void OS_SetPeriodicAlarm(OSAlarm *alarm, u32 start_lo, u32 start_hi, s64 period,
                         OSAlarmHandler handler, void *arg)
{
    OSIntrMode prev_irq;

    if (!alarm || alarm->handler)
        OS_Terminate();

    prev_irq = OS_DisableInterrupts();
    OS_ALARM_SET_PERIOD(alarm, period);
    alarm->start_lo = start_lo;
    alarm->start_hi = start_hi;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, 0);
    OS_RestoreInterrupts(prev_irq);
}
