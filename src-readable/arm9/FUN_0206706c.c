// FUN_0206706c - readable. matched: src/arm9/FUN_0206706c.c
/* Insert a high-priority message at the front of an OSMessageQueue, optionally blocking while full. */
#include "psz_nitro_arm_v5.h"

s32 OS_JamMessage(OSMessageQueue *mq, s32 msg, s32 flags)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    while (mq->msg_count <= mq->used_count) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(prev_irq);
            return 0;
        }
        OS_SleepThread(&mq->queue_send);
    }
    mq->first_index = (mq->first_index + mq->msg_count - 1) % mq->msg_count;
    mq->msg_array[mq->first_index] = msg;
    mq->used_count++;
    OS_WakeupThread(&mq->queue_receive);
    OS_RestoreInterrupts(prev_irq);
    return 1;
}
