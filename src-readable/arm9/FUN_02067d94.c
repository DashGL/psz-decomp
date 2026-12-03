// FUN_02067d94 - readable. matched: src/arm9/FUN_02067d94.c
/* Return nonzero if the OS system tick timer has been initialized. */
#include <psz_nitro_arm_v2.h>

s32 OS_IsTickAvailable(void)
{
    return g_OSTickState.initialized;
}
