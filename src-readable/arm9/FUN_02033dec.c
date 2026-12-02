// FUN_02033dec - readable. matched: src/arm9/FUN_02033dec.c
/* Look up an animation slot by handle and attach it to a 3D model object. */
#include <psz_resmgr.h>

void ResMgr_AttachAnimByHandle(ResMgr *mgr, ResModelObj *model, u32 anim_id)
{
    ResAnimSlot *anm_slot = ResMgr_GetAnimSlot(mgr, anim_id);

    if (model)
        if (anm_slot)
            Model3D_AttachAnim(model, anm_slot->anim_type, anm_slot->nns_res_anm);
}
