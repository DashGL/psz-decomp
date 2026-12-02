// FUN_02033f30 - readable. matched: src/arm9/FUN_02033f30.c
/* Bind a texture handle to a model handle immediately if loaded, else queue deferred bind. */
#include <psz_resmgr.h>

void ResMgr_BindModelTex(ResMgr *mgr, u32 mdl_id, u32 tex_id)
{
    ResTexSlot *tex_slot = ResMgr_GetTexSlot(mgr, tex_id);
    ResModelSlot *mdl_slot = ResMgr_GetModelSlot(mgr, mdl_id);

    if (mdl_slot) {
        if (tex_slot) {
            if (tex_slot->ready_flag) {
                ResMgr_BindModelTexImmediate(mgr, mdl_id, tex_id);
                return;
            }
            ResMgr_QueueDeferredTexBind(mgr, mdl_id, tex_id);
        }
    }
}
