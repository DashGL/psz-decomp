// FUN_020669dc - readable. matched: src/arm9/FUN_020669dc.c
/* Suspend the current thread, optionally enqueueing it on a wait queue, and reschedule. */
#include <psz_nitro_arm_v2.h>

void OS_SleepThread(OSThreadQueue *queue)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    OSThread *cur_thread = *g_OSThreadInfoRef.current_ptr;

    if (queue) {
        cur_thread->queue = queue;
        OSi_InsertLinkToQueue(queue, cur_thread);
    }
    cur_thread->state = OS_THREAD_STATE_WAITING;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(prev_irq);
}
