// FUN_02066f34 - readable. matched: src/arm9/FUN_02066f34.c
/* Enqueue a message at the tail of an OSMessageQueue, optionally blocking while full. */
#include "psz_nitro_arm_v5.h"

s32 OS_SendMessage(OSMessageQueue *mq, s32 msg, s32 flags)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    s32 tail_idx;
    while (mq->msg_count <= mq->used_count) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(prev_irq);
            return 0;
        }
        OS_SleepThread(&mq->queue_send);
    }
    tail_idx = (mq->first_index + mq->used_count) % mq->msg_count;
    mq->msg_array[tail_idx] = msg;
    mq->used_count++;
    OS_WakeupThread(&mq->queue_receive);
    OS_RestoreInterrupts(prev_irq);
    return 1;
}
