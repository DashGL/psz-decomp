// FUN_02067f88 - readable. matched: src/arm9/FUN_02067f88.c
/* Shut down the OS alarm subsystem and release Timer 1 reservation. */
#include <psz_nitro_arm_v2.h>

void OS_EndAlarm(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();

    if (g_OSAlarmWorkRef.initialized) {
        OSi_UnsetTimerReserved(OS_ALARM_TIMER_INDEX);
        g_OSAlarmWorkRef.initialized = 0;
    }
    OS_RestoreInterrupts(prev_irq);
}
