// FUN_020be4b4 - readable. matched: src/arm9/FUN_020be4b4.c
/* Look up a collision handle and unlink its slot from the active collision list if occupied. */
#include <psz_engine_v4.h>

void Col2DMgr_DeactivateHandle(Col2DMgr *mgr, u32 handle)
{
    Col2DSlot *entry = Col2DMgr_FindSlotByHandle(mgr, handle);

    if (entry) {
        s32 is_empty = ENG4_IS_NULL_SLOT(entry->shape_obj);

        if (is_empty == 0)
            Col2DMgr_UnlinkSlotActive(mgr, entry);
    }
}
