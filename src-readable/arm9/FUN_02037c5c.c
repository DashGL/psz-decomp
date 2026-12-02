// FUN_02037c5c - readable. matched: src/arm9/FUN_02037c5c.c
/* Release a registered texture slot by handle ID if within range and occupied. */
#include <psz_resmgr.h>

int ResMgr_UnregisterTex(ResMgr *mgr, u16 slot_id)
{
    if (slot_id < mgr->tex_cap) {
        ResTexSlot *slot = &mgr->tex_slots[slot_id];
        u32 occupied = ResTexSlot_HasBufBool(slot);

        if (occupied == 1) {
            ResTexSlot_Release(slot);
            return 1;
        }
    }
    return 0;
}
