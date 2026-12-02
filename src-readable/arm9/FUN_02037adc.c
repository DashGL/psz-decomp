// FUN_02037adc - readable. matched: src/arm9/FUN_02037adc.c
/* Register an NSBMD buffer in ResMgr (incrementing refcount on duplicate) and return ID. */
#include <psz_resmgr.h>

u16 ResMgr_RegisterModel(ResMgr *mgr, void *res_buf, u32 kind)
{
    u32 slot_idx = 0;
    u32 cap = mgr->model_cap;

    for (; slot_idx < cap; slot_idx++) {
        ResModelSlot *slot = &mgr->model_slots[slot_idx];
        u32 matched = (slot->resource_buf == res_buf && slot->kind == kind);

        if (matched == 1) {
            slot->ref_count++;
            return slot_idx;
        }
    }
    for (slot_idx = 0; slot_idx < mgr->model_cap; slot_idx++) {
        if (!ResModelSlot_IsOccupied(&mgr->model_slots[slot_idx])) {
            if (ResModelSlot_Init(&mgr->model_slots[slot_idx], res_buf, slot_idx, kind) == 1) {
                if (NnsResMdl_HasEmbeddedTex(res_buf))
                    ResMgr_QueueModelTexLoad(mgr, slot_idx);
                return slot_idx;
            }
            return RESMGR_HANDLE_NONE;
        }
    }
    return RESMGR_HANDLE_NONE;
}
