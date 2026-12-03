// FUN_020666e8 - readable. matched: src/arm9/FUN_020666e8.c
/* Return nonzero if the NitroSDK thread scheduler has been initialized. */
#include <psz_nitro_arm_v2.h>

s32 OS_IsThreadAvailable(void)
{
    return g_OSThreadAvailable[0];
}
