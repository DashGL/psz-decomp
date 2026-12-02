// FUN_02033db0 - readable. matched: src/arm9/FUN_02033db0.c
/* Unlink a model instance from its ResModelSlot list if unreferenced, then delete it. */
#include <psz_resmgr.h>

#ifdef __cplusplus
extern "C" {
#endif

void ResMgr_DestroyModel(ResMgr *mgr, ResModelInstanceCpp *inst)
{
    if (inst) {
        if (!inst->ref_count) {
            for (int slot_idx = 0; slot_idx < mgr->model_cap; slot_idx++) {
                ResModelSlot *slot = &mgr->model_slots[slot_idx];
                if (slot->instance_list == inst) {
                    slot->instance_list = inst->next;
                    break;
                }
            }
        }
        delete inst;
    }
}

#ifdef __cplusplus
}
#endif
