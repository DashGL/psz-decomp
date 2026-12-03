// FUN_02067fc8 - readable. matched: src/arm9/FUN_02067fc8.c
/* Return nonzero if the OS alarm subsystem has been initialized. */
#include <psz_nitro_arm_v2.h>

s32 OS_IsAlarmAvailable(void)
{
    return g_OSAlarmWork.initialized;
}
