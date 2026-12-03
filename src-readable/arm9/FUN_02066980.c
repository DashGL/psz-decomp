// FUN_02066980 - readable. matched: src/arm9/FUN_02066980.c
/* Cancel a thread's sleep alarm if one is currently active. */
#include <psz_nitro_arm_v2.h>

void OS_CancelThreadAlarm(OSThread *thread)
{
    void *sleep_alarm = thread->alarm_for_sleep;
    if (sleep_alarm)
        OS_CancelAlarm(sleep_alarm);
}
