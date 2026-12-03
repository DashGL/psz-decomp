// FUN_02011974 - readable. matched: src/arm9/FUN_02011974.c
/* Initialize an intrusive NNS_Fnd doubly linked list header with zero elements and the given link byte offset. */
#include "psz_arm_tail_v1.h"

void NNS_FndInitList(At1NnsFndList *list, u16 link_offset)
{
    list->head = 0;
    list->tail = 0;
    list->count = 0;
    list->offset = link_offset;
}
