// FUN_0204152c - readable. matched: src/arm9/FUN_0204152c.c
// Constructs the 68-byte SceneLandManager, resets handles, and registers it as the global singleton.

#include <psz_scene.h>

extern SceneLandManager *g_SceneLandManager;

SceneLandManager *SceneLandManager_Ctor(SceneLandManager *mgr) {
    mgr->land_narc = 0;
    mgr->land_param = 0;
    mgr->set_raw_buf = 0;
    mgr->set_table = 0;
    mgr->land_mdl_id = SCENE_HANDLE_NONE;
    mgr->land_ta_id = SCENE_HANDLE_NONE;
    mgr->land_tex_id = SCENE_HANDLE_NONE;
    mgr->land_tex_buf = 0;
    mgr->land_collision = 0;
    mgr->fp_narc = 0;
    mgr->fp_tex_buf = 0;
    SceneSkyHandles_Reset(&mgr->fp_large);
    SceneSkyHandles_Reset(&mgr->fp_small);
    g_SceneLandManager = mgr;
    return mgr;
}
