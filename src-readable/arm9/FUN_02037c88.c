// FUN_02037c88 - readable. matched: src/arm9/FUN_02037c88.c
/* Register an animation resource buffer in ResMgr (refcounting duplicates) and return ID. */
#include <psz_resmgr.h>

u16 ResMgr_RegisterAnim(ResMgr *mgr, void *res_buf, u32 arg, u32 kind)
{
    u32 slot_idx = 0;
    u32 cap = mgr->anim_cap;

    for (; slot_idx < cap; slot_idx++) {
        ResAnimSlot *slot = &mgr->anim_slots[slot_idx];
        u32 matched = (slot->resource_buf == res_buf && slot->kind == kind);

        if (matched == 1) {
            slot->ref_count++;
            return slot_idx;
        }
    }
    for (slot_idx = 0; slot_idx < mgr->anim_cap; slot_idx++) {
        if (!ResAnimSlot_IsOccupied(&mgr->anim_slots[slot_idx])) {
            ResAnimSlot_Init(&mgr->anim_slots[slot_idx], res_buf, slot_idx, arg, kind);
            return slot_idx;
        }
    }
    return RESMGR_HANDLE_NONE;
}
