// FUN_02033fcc - readable. matched: src/arm9/FUN_02033fcc.c
/* Release the NNS texture binding on a registered model slot by handle ID. */
#include <psz_resmgr.h>

void ResMgr_UnbindModelTex(ResMgr *mgr, u32 mdl_id)
{
    ResModelSlot *mdl_slot = ResMgr_GetModelSlot(mgr, mdl_id);

    if (mdl_slot)
        NnsMdl_ReleaseTex(ResModelSlot_GetNnsMdl(mdl_slot));
}
