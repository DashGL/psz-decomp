// FUN_02066a2c - readable. matched: src/arm9/FUN_02066a2c.c
/* Drain every sleeping thread from an OSThreadQueue, mark each READY, and trigger rescheduling. */
#include "psz_nitro_arm_v5.h"

void OS_WakeupThread(OSThreadQueue *queue)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (queue->head) {
        if (queue->head) {
            do {
                OSThread *woken_thread = OSi_PopThreadQueue(queue);
                woken_thread->state = OS_THREAD_STATE_READY;
                woken_thread->queue = 0;
                woken_thread->queue_next = 0;
                woken_thread->queue_prev = 0;
            } while (queue->head);
        }
        queue->tail = 0;
        queue->head = 0;
        OS_RescheduleThread();
    }
    OS_RestoreInterrupts(prev_irq);
}
