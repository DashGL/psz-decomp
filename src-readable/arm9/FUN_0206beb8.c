// FUN_0206beb8 - readable. matched: src/arm9/FUN_0206beb8.c
/* Prepend a sleep callback node onto the PM pre-sleep callback list. */
#include <psz_nitro_arm_v2.h>

u32 PM_PrependPreSleepCallback(PMSleepCallbackInfo *info)
{
    return PMi_PrependCallbackToList(g_PMPreSleepList, info);
}
