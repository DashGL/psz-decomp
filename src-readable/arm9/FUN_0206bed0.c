// FUN_0206bed0 - readable. matched: src/arm9/FUN_0206bed0.c
/* Append a sleep callback node onto the PM post-sleep callback list. */
#include <psz_nitro_arm_v2.h>

u32 PM_AppendPostSleepCallback(PMSleepCallbackInfo *info)
{
    return PMi_AppendCallbackToList(g_PMPostSleepList, info);
}
