// FUN_020668a8 - readable. matched: src/arm9/FUN_020668a8.c
/* Finalize the current thread by unlocking its mutexes, unlinking it, and waking joiners. */
#include "psz_nitro_arm_v4.h"

void OSi_ExitThread_Destroy(void)
{
    OSThread *cur_thread = *g_OsThreadSys.current_thread_ptr;
    OS_DisableScheduler();
    OSi_UnlockAllMutex(cur_thread);
    if (cur_thread->queue)
        OSi_RemoveSpecifiedThreadFromQueue(cur_thread->queue, cur_thread);
    OSi_RemoveThreadFromList(cur_thread);
    cur_thread->state = OS_THREAD_STATE_TERMINATED;
    OS_WakeupThread(&cur_thread->join_queue);
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_Terminate();
}
