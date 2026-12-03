// FUN_020d79b4 - readable. matched: src/arm9/FUN_020d79b4.c
/* Append a server node to the back of a ServerBrowsing query queue. */
#include "psz_upper_v3.h"

void SbQueryQueue_PushBack(SbQueryQueue *queue, SbQueryNode *node)
{
    SbQueryNode *prev_tail = queue->tail;
    if (prev_tail)
        prev_tail->next = node;
    queue->tail = node;
    node->next = 0;
    if (!queue->head)
        queue->head = node;
    queue->count++;
}
