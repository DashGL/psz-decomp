// FUN_02066fc8 - readable. matched: src/arm9/FUN_02066fc8.c
/* Dequeue a message from the head of an OSMessageQueue, optionally blocking while empty. */
#include "psz_nitro_arm_v5.h"

s32 OS_ReceiveMessage(OSMessageQueue *mq, s32 *msg_out, s32 flags)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    while (mq->used_count == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(prev_irq);
            return 0;
        }
        OS_SleepThread(&mq->queue_receive);
    }
    if (msg_out)
        *msg_out = mq->msg_array[mq->first_index];
    mq->first_index = (mq->first_index + 1) % mq->msg_count;
    mq->used_count--;
    OS_WakeupThread(&mq->queue_send);
    OS_RestoreInterrupts(prev_irq);
    return 1;
}
