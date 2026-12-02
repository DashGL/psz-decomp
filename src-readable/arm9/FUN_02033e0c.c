// FUN_02033e0c - readable. matched: src/arm9/FUN_02033e0c.c
/* Resolve primary and optional secondary animation handles and attach as a blend pair. */
#include <psz_resmgr.h>

void ResMgr_AttachBlendAnim(ResMgr *mgr, ResModelObj *model, u32 anim_id_a, u32 anim_id_b)
{
    ResAnimSlot *slot_a = ResMgr_GetAnimSlot(mgr, anim_id_a);
    ResAnimSlot *slot_b = ResMgr_GetAnimSlot(mgr, anim_id_b);

    if (model && slot_a) {
        if (slot_b) {
            Model3D_AttachBlendAnim(model, slot_a->anim_type, slot_a->nns_res_anm, slot_b->nns_res_anm);
            return;
        }
        Model3D_AttachBlendAnim(model, slot_a->anim_type, slot_a->nns_res_anm, 0);
    }
}
