// FUN_02064840 - readable. matched: src/arm9/FUN_02064840.c
/* Return TRUE if the Multiboot background task thread has been initialized. */
#include "psz_nitro_arm_v3.h"

s32 MBi_IsTaskAvailable(void)
{
    return g_MbTaskWork != 0;
}
