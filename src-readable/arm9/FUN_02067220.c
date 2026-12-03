// FUN_02067220 - readable. matched: src/arm9/FUN_02067220.c
/* Release one recursive lock level on an OSMutex and wake waiting threads when fully unlocked. */
#include <psz_nitro_arm_v2.h>

void OS_UnlockMutex(OSMutex *mutex)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    OSThread *cur_thread = g_OSCurrentThreadSlot.current;

    if (mutex->thread == cur_thread && --mutex->count == 0) {
        OSi_DequeueItem(cur_thread, mutex);
        mutex->thread = 0;
        OS_WakeupThread(&mutex->queue);
    }
    OS_RestoreInterrupts(prev_irq);
}
