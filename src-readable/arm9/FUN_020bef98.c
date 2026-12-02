// FUN_020bef98 - readable. matched: src/arm9/FUN_020bef98.c
/* Insert a collision slot at the head of one of the three doubly-linked group lists. */
#include <psz_engine_v4.h>

void Col2DMgr_InsertIntoGroupList(Col2DMgr *mgr, s32 group_idx, Col2DSlot *entry)
{
    Col2DSlot *group_heads[3];
    Col2DSlot *sentinel;

    group_heads[0] = &mgr->list_heads[0];
    group_heads[1] = &mgr->list_heads[1];
    group_heads[2] = &mgr->list_heads[2];
    sentinel = group_heads[group_idx];
    entry->prev = sentinel;
    entry->next = sentinel->next;
    if (sentinel->next)
        sentinel->next->prev = entry;
    sentinel->next = entry;
}
