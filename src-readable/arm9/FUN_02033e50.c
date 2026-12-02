// FUN_02033e50 - readable. matched: src/arm9/FUN_02033e50.c
/* Look up an animation handle and attach it via the type-A model animation binder. */
#include <psz_resmgr.h>

void ResMgr_AttachAnimTypeA(ResMgr *mgr, ResModelObj *model, u32 anim_id)
{
    ResAnimSlot *anm_slot = ResMgr_GetAnimSlot(mgr, anim_id);

    if (model && anm_slot)
        if (anm_slot)
            Model3D_AttachAnimA(model, anm_slot->anim_type, anm_slot->nns_res_anm);
}
