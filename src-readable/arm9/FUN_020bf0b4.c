// FUN_020bf0b4 - readable. matched: src/arm9/FUN_020bf0b4.c
/* Return every hit node in a collision slot's hit list to the pool and reset hit count. */
#include <psz_engine_v4.h>

void Col2DSlot_ClearHitList(Col2DSlot *entry)
{
    Col2DHitNode *cursor = entry->hit_head;

    while (cursor) {
        Col2DHitNode *following = cursor->next;

        Col2DPool_FreeHitNode(Col2DPool_GetInstance(), cursor);
        cursor = following;
    }
    entry->hit_head = 0;
    entry->hit_count = 0;
}
