// FUN_020672b8 - readable. matched: src/arm9/FUN_020672b8.c
/* Attempt to acquire an OSMutex without blocking, returning 1 on success or 0 if held elsewhere. */
#include <psz_nitro_arm_v2.h>

s32 OS_TryLockMutex(OSMutex *mutex)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    OSThread *holder = mutex->thread;
    OSThread *cur_thread = g_OSCurrentThreadSlot.current;
    s32 acquired;

    if (!holder) {
        mutex->thread = cur_thread;
        mutex->count++;
        OSi_EnqueueTail(cur_thread, mutex);
        acquired = 1;
    } else if (holder != cur_thread)
        acquired = 0;
    else {
        mutex->count++;
        acquired = 1;
    }
    OS_RestoreInterrupts(prev_irq);
    return acquired;
}
