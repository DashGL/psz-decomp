// FUN_020415f8 - readable. matched: src/arm9/FUN_020415f8.c
// Unregisters and frees all room land, backdrop (skybox), texture, and spawn-set resources.

#include <psz_scene.h>

extern "C" {
extern void *g_ResMgr;

void SceneLandManager_UnloadRoom(SceneLandManager *mgr) {
    void *res_mgr;
    void *buf;
    SceneArchiveSlot *arc;

    mgr->land_param = 0;
    mgr->land_collision = 0;
    mgr->set_table = 0;
    res_mgr = g_ResMgr;
    SceneLandManager_UnregisterSky(mgr, &mgr->fp_small);
    SceneLandManager_UnregisterSky(mgr, &mgr->fp_large);
    if (res_mgr && ResMgr_UnregisterTex(res_mgr, mgr->fp_large.tex_id)) {
        mgr->fp_large.tex_id = SCENE_HANDLE_NONE;
        mgr->fp_small.tex_id = SCENE_HANDLE_NONE;
    }
    SceneSkyHandles_Reset(&mgr->fp_large);
    SceneSkyHandles_Reset(&mgr->fp_small);
    buf = mgr->fp_tex_buf;
    if (buf) {
        psz_delete_array(buf);
        mgr->fp_tex_buf = 0;
    }
    arc = mgr->fp_narc;
    if (arc) {
        delete arc;
        mgr->fp_narc = 0;
    }
    if (res_mgr) {
        if (ResMgr_UnregisterAnim(res_mgr, mgr->land_ta_id))
            mgr->land_ta_id = SCENE_HANDLE_NONE;
        ResMgr_UnbindModelTex(res_mgr, mgr->land_mdl_id);
        if (ResMgr_UnregisterModel(res_mgr, mgr->land_mdl_id))
            mgr->land_mdl_id = SCENE_HANDLE_NONE;
        if (ResMgr_UnregisterTex(res_mgr, mgr->land_tex_id))
            mgr->land_tex_id = SCENE_HANDLE_NONE;
    }
    mgr->land_mdl_id = SCENE_HANDLE_NONE;
    mgr->land_ta_id = SCENE_HANDLE_NONE;
    mgr->land_tex_id = SCENE_HANDLE_NONE;
    buf = mgr->land_tex_buf;
    if (buf) {
        psz_delete_array(buf);
        mgr->land_tex_buf = 0;
    }
    arc = mgr->land_narc;
    if (arc) {
        delete arc;
        mgr->land_narc = 0;
    }
    buf = mgr->set_raw_buf;
    if (buf) {
        psz_delete_array(buf);
        mgr->set_raw_buf = 0;
    }
}
}
