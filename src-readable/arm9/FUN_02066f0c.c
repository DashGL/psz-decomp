// FUN_02066f0c - readable. matched: src/arm9/FUN_02066f0c.c
/* Initialize an OSMessageQueue with its backing ring buffer and capacity. */
#include <psz_nitro_arm_v2.h>

void OS_InitMessageQueue(OSMessageQueue *mq, void **msg_array, s32 msg_count)
{
    mq->queue_send.tail = 0;
    mq->queue_send.head = 0;
    mq->queue_receive.tail = 0;
    mq->queue_receive.head = 0;
    mq->msg_array = msg_array;
    mq->msg_count = msg_count;
    mq->first_index = 0;
    mq->used_count = 0;
}
