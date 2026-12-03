// FUN_02068114 - readable. matched: src/arm9/FUN_02068114.c
/* Schedule a one-shot OSAlarm to fire after the specified tick offset from the current tick. */
#include <psz_nitro_arm_v2.h>

void OS_SetAlarm(OSAlarm *alarm, s64 tick, OSAlarmHandler handler, void *arg)
{
    OSIntrMode prev_irq;

    if (!alarm || alarm->handler)
        OS_Terminate();

    prev_irq = OS_DisableInterrupts();
    alarm->period_lo = 0;
    alarm->period_hi = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, tick + OS_GetTick());
    OS_RestoreInterrupts(prev_irq);
}
