// FUN_020418c8 - readable. matched: src/arm9/FUN_020418c8.c
// Unregisters the animations and model handle for one SceneSkyHandles backdrop layer.

#include <psz_scene.h>

extern void *g_ResMgr;

void SceneLandManager_UnregisterSky(SceneLandManager *mgr, SceneSkyHandles *sky) {
    void *res_mgr = g_ResMgr;
    if (res_mgr) {
        if (ResMgr_UnregisterAnim(res_mgr, sky->anim_ids[2]))
            sky->anim_ids[2] = SCENE_HANDLE_NONE;
        if (ResMgr_UnregisterAnim(res_mgr, sky->anim_ids[0]))
            sky->anim_ids[0] = SCENE_HANDLE_NONE;
        ResMgr_UnbindModelTex(res_mgr, sky->mdl_id);
        if (ResMgr_UnregisterModel(res_mgr, sky->mdl_id))
            sky->mdl_id = SCENE_HANDLE_NONE;
    }
}
