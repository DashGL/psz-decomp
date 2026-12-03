// FUN_02067fd8 - readable. matched: src/arm9/FUN_02067fd8.c
/* Initialize an OSAlarm struct by clearing its handler callback and cancellation tag. */
#include <psz_nitro_arm_v2.h>

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = 0;
    alarm->tag = 0;
}
