// FUN_02033d30 - readable. matched: src/arm9/FUN_02033d30.c
/* Instantiate an extended 3D model from mdl_id and register it with ResMgr. */
#include <psz_resmgr.h>

ResModelObj *ResMgr_CreateModelEx(ResMgr *mgr, u32 mdl_id, void *arg_a, void *arg_b, int mode)
{
    ResModelSlot *mdl_slot = ResMgr_GetModelSlot(mgr, mdl_id);

    if (mdl_slot) {
        ResModelObj *obj = ResModelSlot_AllocInstanceEx(mdl_slot, arg_a, arg_b, mode);
        ResMgr_RegisterInstance(mgr, obj, mode);
        return obj;
    }
    return 0;
}
