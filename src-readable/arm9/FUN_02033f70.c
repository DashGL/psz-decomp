// FUN_02033f70 - readable. matched: src/arm9/FUN_02033f70.c
/* Immediately release old texture binding on a model slot and bind a loaded NNSG3dResTex. */
#include <psz_resmgr.h>

void ResMgr_BindModelTexImmediate(ResMgr *mgr, u32 mdl_id, u32 tex_id)
{
    ResTexSlot *tex_slot = ResMgr_GetTexSlot(mgr, tex_id);
    ResModelSlot *mdl_slot = ResMgr_GetModelSlot(mgr, mdl_id);

    if (mdl_slot && tex_slot) {
        NnsMdl_ReleaseTex(ResModelSlot_GetNnsMdl(mdl_slot));
        mdl_slot->tex_bind_word &= ~RESMGR_MODEL_TEX_BOUND_BIT;
        if (NnsMdl_BindTex(ResModelSlot_GetNnsMdl(mdl_slot), tex_slot->nns_res_tex) == 1) {
            mdl_slot->tex_bind_word |= RESMGR_MODEL_TEX_BOUND_BIT;
            ResModelSlot_SetTexBind(mdl_slot, tex_id);
        }
    }
}
