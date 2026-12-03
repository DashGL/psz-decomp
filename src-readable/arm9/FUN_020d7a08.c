// FUN_020d7a08 - readable. matched: src/arm9/FUN_020d7a08.c
/* Unlink a matching node from a singly-linked ServerBrowsing query queue. */
#include "psz_upper_v5.h"

s32 SbQueryQueue_Remove(SbQueryQueue *queue, SbQueryNode *target)
{
    SbQueryNode *curr_node = queue->head;
    SbQueryNode *prev_node = 0;
    while (curr_node) {
        if (curr_node == target) {
            if (prev_node)
                prev_node->next = curr_node->next;
            if (queue->head == curr_node)
                queue->head = curr_node->next;
            if (queue->tail == curr_node)
                queue->tail = prev_node;
            queue->count--;
            return 1;
        }
        prev_node = curr_node;
        curr_node = curr_node->next;
    }
    return 0;
}
