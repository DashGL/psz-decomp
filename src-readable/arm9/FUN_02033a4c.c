// FUN_02033a4c - readable. matched: src/arm9/FUN_02033a4c.c
/* Append a child node to a stage owner's intrusive node list. */
#include <psz_stage_v2.h>

void StageNodeList_Append(StageNodeListOwner *owner, void *node)
{
    void *head = owner->head;
    if (!head) {
        owner->head = node;
        return;
    }
    StageNodeList_PushBack(head, node);
}
