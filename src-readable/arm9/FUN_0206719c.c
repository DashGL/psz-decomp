// FUN_0206719c - readable. matched: src/arm9/FUN_0206719c.c
/* Acquire a recursive OSMutex for the current thread, sleeping on its wait queue if contended. */
#include "psz_nitro_arm_v5.h"

void OS_LockMutex(OSMutex *mutex)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    OSThread *cur_thread = g_OsThreadInfo.current;
    while (1) {
        OSThread *owner_thread = mutex->thread;
        if (!owner_thread) {
            mutex->thread = cur_thread;
            mutex->count++;
            OSi_EnqueueMutex(cur_thread, mutex);
            break;
        }
        if (owner_thread == cur_thread) {
            mutex->count++;
            break;
        }
        cur_thread->mutex = mutex;
        OS_SleepThread(&mutex->queue);
        cur_thread->mutex = 0;
    }
    OS_RestoreInterrupts(prev_irq);
}
