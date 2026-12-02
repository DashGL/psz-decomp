// FUN_020bed1c - readable. matched: src/arm9/FUN_020bed1c.c
/* Mark an occupied collision handle as pending-free and decrement the manager active count. */
#include <psz_engine_v4.h>

void Col2DMgr_MarkHandlePendingFree(Col2DMgr *mgr, u32 handle)
{
    Col2DSlot *entry = Col2DMgr_FindSlotByHandle(mgr, handle);

    if (entry) {
        s32 is_empty = ENG4_IS_NULL_SLOT(entry->shape_obj);

        if (is_empty == 0) {
            entry->pending_free = 1;
            --mgr->active_count;
        }
    }
}
