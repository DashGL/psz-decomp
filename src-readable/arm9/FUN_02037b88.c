// FUN_02037b88 - readable. matched: src/arm9/FUN_02037b88.c
/* Release one reference on a registered model slot by handle ID if valid and occupied. */
#include <psz_resmgr.h>

u32 ResMgr_UnregisterModel(ResMgr *mgr, u32 slot_id)
{
    if (slot_id < mgr->model_cap) {
        if (ResModelSlot_IsOccupied(&mgr->model_slots[slot_id]) == 1) {
            ResModelSlot_Release(&mgr->model_slots[slot_id]);
            return 1;
        }
    }
    return 0;
}
