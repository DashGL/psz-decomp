// FUN_020bedf0 - readable. matched: src/arm9/FUN_020bedf0.c
/* Release every slot in the 100-entry 2D collision manager table. */
#include <psz_engine_v4.h>

void Col2DMgr_ClearAllSlots(Col2DMgr *mgr)
{
    Col2DSlot *entry = mgr->slots;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < COL2D_SLOT_CAPACITY; slot_idx++) {
        Col2DMgr_ReleaseSlot(mgr, entry);
        entry++;
    }
}
