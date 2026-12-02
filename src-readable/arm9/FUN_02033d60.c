// FUN_02033d60 - readable. matched: src/arm9/FUN_02033d60.c
/* Instantiate a type-B 3D model from mdl_id with an optional initial animation. */
#include <psz_resmgr.h>

ResModelObj *ResMgr_CreateModelB(ResMgr *mgr, u32 mdl_id, int mode, u32 anim_id)
{
    ResModelSlot *mdl_slot = ResMgr_GetModelSlot(mgr, mdl_id);
    ResAnimSlot *anm_slot = ResMgr_GetAnimSlot(mgr, anim_id);

    if (mdl_slot) {
        ResModelObj *obj;
        if (anm_slot)
            obj = ResModelSlot_AllocInstanceB(mdl_slot, anm_slot->anim_type, mode, anm_slot->nns_res_anm);
        else
            obj = ResModelSlot_AllocInstanceB(mdl_slot, RESMGR_ANIM_NONE, mode, 0);
        ResMgr_RegisterInstance(mgr, obj, mode);
        return obj;
    }
    return 0;
}
