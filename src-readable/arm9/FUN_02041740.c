// FUN_02041740 - readable. matched: src/arm9/FUN_02041740.c
// Registers /lnd/md (bound to room .nsbtx) and optional /lnd/ta texture animation from the mounted land NARC.

#include <psz_scene.h>

extern void *g_ResMgr;
extern const char g_LndModelEntry[];
extern const char g_LndTexAnimEntry[];

void SceneLandManager_RegisterLand(SceneLandManager *mgr) {
    if (mgr->land_narc) {
        void *res_mgr = g_ResMgr;
        if (res_mgr) {
            void *res_buf = NARC_GetFileByName(mgr->land_narc, g_LndModelEntry);
            mgr->land_mdl_id = ResMgr_RegisterModel(res_mgr, res_buf, 0);
            ResMgr_BindModelTex(res_mgr, mgr->land_mdl_id, mgr->land_tex_id);
            res_buf = NARC_GetFileByName(mgr->land_narc, g_LndTexAnimEntry);
            if (res_buf)
                mgr->land_ta_id = ResMgr_RegisterAnim(res_mgr, res_buf, 4, 0);
        }
    }
}
