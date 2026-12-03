// FUN_02067108 - readable. matched: src/arm9/FUN_02067108.c
/* Peek at the front message in an OSMessageQueue without removing it, optionally blocking. */
#include <psz_nitro_arm_v2.h>

s32 OS_ReadMessage(OSMessageQueue *mq, void **msg_out, s32 flags)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();

    while (!mq->used_count) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OS_RestoreInterrupts(prev_irq);
            return 0;
        }
        OS_SleepThread(&mq->queue_receive);
    }

    if (msg_out)
        *msg_out = mq->msg_array[mq->first_index];

    OS_RestoreInterrupts(prev_irq);
    return 1;
}
