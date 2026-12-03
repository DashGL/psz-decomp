// FUN_0206bf00 - readable. matched: src/arm9/FUN_0206bf00.c
/* Remove a sleep callback node from the PM post-sleep callback list. */
#include <psz_nitro_arm_v2.h>

void PM_DeletePostSleepCallback(PMSleepCallbackInfo *info)
{
    PMi_DeleteCallbackFromList(g_PMPostSleepList, info);
}
