// FUN_02066abc - readable. matched: src/arm9/FUN_02066abc.c
/* Select the highest-priority ready OSThread from the global thread list. */
#include <psz_nitro_arm_v2.h>

OSThread *OS_SelectThread(void)
{
    OSThread *candidate = g_OSThreadInfo.list;

    while (candidate && candidate->state != OS_THREAD_STATE_READY)
        candidate = candidate->next;

    return candidate;
}
