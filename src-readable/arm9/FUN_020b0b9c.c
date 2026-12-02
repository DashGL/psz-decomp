// FUN_020b0b9c - readable. matched: src/arm9/FUN_020b0b9c.c
/* Release the stage model actor's model slot and unregister its valid texture and model asset IDs. */
#include <psz_ui_v3.h>

void StageModelActor_UnregisterAssets(StageModelActor *actor)
{
    void *res_mgr = g_ResMgr;

    if (res_mgr) {
        ResMgr_ReleaseModelSlot(res_mgr, actor->model_asset_id);
        if (actor->tex_asset_id != STAGE_MODEL_ASSET_NONE)
            ResMgr_UnregisterTex(res_mgr, actor->tex_asset_id);
        if (actor->model_asset_id != STAGE_MODEL_ASSET_NONE)
            ResMgr_UnregisterModel(res_mgr, actor->model_asset_id);
    }
}
