// FUN_020beb44 - readable. matched: src/arm9/FUN_020beb44.c
/* Allocate a hit node from the pool, populate pair metadata, and append it to the owner slot. */
#include <psz_engine_v4.h>

void Col2DMgr_RecordHitPair(Col2DMgr *mgr, const Col2DHitOwner *owner, const Col2DHitDesc *desc)
{
    Col2DHitNode *hit_node = Col2DPool_AllocHitNode(Col2DPool_GetInstance());

    if (hit_node) {
        Col2DHitNode_Fill(
            mgr, hit_node, owner->flags, owner->pos, desc->pos, desc->flags, desc->slot->shape_obj);
        Col2DHitList_Append(mgr, owner->slot, hit_node);
    }
}
