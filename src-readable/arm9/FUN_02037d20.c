// FUN_02037d20 - readable. matched: src/arm9/FUN_02037d20.c
/* Release one reference on a registered animation slot by handle ID if valid and occupied. */
#include <psz_resmgr.h>

u32 ResMgr_UnregisterAnim(ResMgr *mgr, u32 slot_id)
{
    if (slot_id < mgr->anim_cap) {
        if (ResAnimSlot_IsOccupied(&mgr->anim_slots[slot_id]) == 1) {
            ResAnimSlot_Release(&mgr->anim_slots[slot_id]);
            return 1;
        }
    }
    return 0;
}
