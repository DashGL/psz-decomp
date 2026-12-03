// FUN_02066904 - readable. matched: src/arm9/FUN_02066904.c
/* Terminate a thread, release its held mutexes and sleep alarm, unlink it, and wake joiners. */
#include "psz_nitro_arm_v5.h"

void OS_DestroyThread(OSThread *thread)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (g_OsThreadSys.current == thread)
        OSi_ExitThreadInternal();
    OS_DisableScheduler();
    OSi_UnlockAllMutex(thread);
    OSi_CancelThreadAlarm(thread);
    if (thread->queue)
        OSi_RemoveThreadFromQueue(thread->queue, thread);
    OSi_RemoveThreadFromList(thread);
    thread->state = OS_THREAD_STATE_TERMINATED;
    OS_WakeupThread(&thread->join_queue);
    OS_EnableScheduler();
    OS_RestoreInterrupts(prev_irq);
    OS_CheckStackAndReschedule();
}
