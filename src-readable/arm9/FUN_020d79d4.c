// FUN_020d79d4 - readable. matched: src/arm9/FUN_020d79d4.c
/* Prepend a server node to the front of a ServerBrowsing query queue. */
#include "psz_upper_v3.h"

void SbQueryQueue_PushFront(SbQueryQueue *queue, SbQueryNode *node)
{
    node->next = queue->head;
    queue->head = node;
    if (!queue->tail)
        queue->tail = node;
    queue->count++;
}
