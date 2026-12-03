// FUN_02067f48 - readable. matched: src/arm9/FUN_02067f48.c
/* Initialize the OS alarm subsystem, reserve Timer 1, and mask Timer 1 interrupts. */
#include <psz_nitro_arm_v2.h>

void OS_InitAlarm(void)
{
    if (g_OSAlarmWorkRef.initialized)
        return;

    g_OSAlarmWorkRef.initialized = 1;
    OSi_SetTimerReserved(OS_ALARM_TIMER_INDEX);
    g_OSAlarmWorkRef.head = 0;
    g_OSAlarmWorkRef.tail = 0;
    OS_DisableIrqMask(OS_IRQ_TIMER1_BIT);
}
