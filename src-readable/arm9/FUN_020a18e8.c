// FUN_020a18e8 - readable. matched: src/arm9/FUN_020a18e8.c
/* Append a stage prop node to the tail of the owner's doubly linked list. */
#include <psz_ui_v3.h>

void StagePropList_AppendNode(StagePropListOwner *owner, StagePropListNode *node)
{
    StagePropListNode *cursor = owner->head;

    if (!cursor) {
        owner->head = node;
        node->next = 0;
        node->prev = 0;
    } else {
        while (cursor->next)
            cursor = cursor->next;
        cursor->next = node;
        node->prev = cursor;
    }
}
