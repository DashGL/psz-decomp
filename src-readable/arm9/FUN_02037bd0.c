// FUN_02037bd0 - readable. matched: src/arm9/FUN_02037bd0.c
/* Register an NSBTX buffer in ResMgr (refcounting duplicates) and queue VRAM upload. */
#include <psz_resmgr.h>

u16 ResMgr_RegisterTex(ResMgr *mgr, void *res_buf)
{
    u32 idx;

    for (idx = 0; idx < mgr->model_cap; idx++) {
        ResTexSlot *slot = &mgr->tex_slots[idx];
        if (ResTexSlot_MatchesBufBool(slot, res_buf) == RES_BOOL_TRUE) {
            slot->ref_count++;
            return idx;
        }
    }
    for (idx = 0; idx < mgr->tex_cap; idx++) {
        ResTexSlot *slot = &mgr->tex_slots[idx];
        if (ResTexSlot_HasBufBool(slot) == RES_BOOL_FALSE) {
            if (ResTexSlot_Init(slot, res_buf, idx) == 1) {
                ResMgr_QueueTexLoad(mgr, idx);
                return idx;
            }
            return RESMGR_HANDLE_NONE;
        }
    }
    return RESMGR_HANDLE_NONE;
}
