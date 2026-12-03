// FUN_02068378 - readable. matched: src/arm9/FUN_02068378.c
/* Initialize the V-Count alarm subsystem state and disable the V-Count interrupt mask. */
#include <psz_nitro_arm_v2.h>

void OS_InitVAlarm(void)
{
    if (g_OSVAlarmWork.initialized)
        return;

    g_OSVAlarmWork.initialized = 1;
    g_OSVAlarmWork.prev_vcount = 0;
    g_OSVAlarmWork.prev_frame = 0;
    OS_DisableIrqMask(OS_IRQ_VCOUNT_BIT);
    g_OSVAlarmWork.tail = 0;
    g_OSVAlarmWork.head = 0;
}
