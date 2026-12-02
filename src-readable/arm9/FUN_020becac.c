// FUN_020becac - readable. matched: src/arm9/FUN_020becac.c
/* Append a hit node to the tail of a collision slot's singly-linked hit list. */
#include <psz_engine_v4.h>

void Col2DHitList_Append(void *unused_mgr, Col2DSlot *slot, Col2DHitNode *hit_node)
{
    Col2DHitNode *cursor = slot->hit_head;

    if (cursor) {
        Col2DHitNode *ahead;

        for (ahead = cursor->next; ahead; ahead = ahead->next)
            cursor = ahead;
        cursor->next = hit_node;
    } else
        slot->hit_head = hit_node;
    slot->hit_count++;
}
