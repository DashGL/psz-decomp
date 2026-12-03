// FUN_020d79ec - readable. matched: src/arm9/FUN_020d79ec.c
/* Pop and return the front server node from a ServerBrowsing query queue, or NULL if empty. */
#include "psz_upper_v3.h"

SbQueryNode *SbQueryQueue_PopFront(SbQueryQueue *queue)
{
    SbQueryNode *front = queue->head;
    if (front) {
        queue->head = front->next;
        if (!queue->head)
            queue->tail = 0;
        queue->count--;
    }
    return front;
}
