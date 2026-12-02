// FUN_02041794 - readable. matched: src/arm9/FUN_02041794.c
// Loads scene/fp/<fp_name>.{narc,nsbtx} and registers large (l.md/ca/ma) and small (s.md/ca/ma) skybox assets.

#include <psz_scene.h>

extern const char *g_SceneMountNames[];
extern void *g_ResMgr;
extern const char g_FpNarcFmt[];
extern const char g_FpTexFmt[];
extern const char g_FpLargeModelEntry[];
extern const char g_FpLargeCamAnimEntry[];
extern const char g_FpLargeMatAnimEntry[];
extern const char g_FpSmallModelEntry[];
extern const char g_FpSmallCamAnimEntry[];
extern const char g_FpSmallMatAnimEntry[];

void SceneLandManager_LoadBackdrop(SceneLandManager *mgr, const SceneLandParam *param) {
    char path[SCENE_PATH_BUF_SIZE];
    NARCArchive *arc;
    void *res_mgr;
    void *res_buf;

    if (!param || !param->fp_name)
        return;
    arc = psz_new(sizeof(*arc));
    if (arc)
        arc = NARC_Ctor(arc, g_SceneMountNames[0], 0);
    mgr->fp_narc = arc;
    if (!arc)
        return;
    crt_snprintf(path, SCENE_PATH_BUF_SIZE, g_FpNarcFmt, mgr->land_param->fp_name);
    NARC_LoadSync(mgr->fp_narc, path, 0);
    crt_snprintf(path, SCENE_PATH_BUF_SIZE, g_FpTexFmt, mgr->land_param->fp_name);
    SceneLand_LoadTexture(path, &mgr->fp_tex_buf, &mgr->fp_large.tex_id);
    mgr->fp_small.tex_id = mgr->fp_large.tex_id;
    res_mgr = g_ResMgr;
    if (!res_mgr)
        return;
    res_buf = NARC_GetFileByName(mgr->fp_narc, g_FpLargeModelEntry);
    mgr->fp_large.mdl_id = ResMgr_RegisterModel(res_mgr, res_buf, 0);
    ResMgr_BindModelTex(res_mgr, mgr->fp_large.mdl_id, mgr->fp_large.tex_id);
    res_buf = NARC_GetFileByName(mgr->fp_narc, g_FpLargeCamAnimEntry);
    if (res_buf)
        mgr->fp_large.anim_ids[0] = ResMgr_RegisterAnim(res_mgr, res_buf, 0, 0);
    res_buf = NARC_GetFileByName(mgr->fp_narc, g_FpLargeMatAnimEntry);
    if (res_buf)
        mgr->fp_large.anim_ids[2] = ResMgr_RegisterAnim(res_mgr, res_buf, 2, 0);
    res_buf = NARC_GetFileByName(mgr->fp_narc, g_FpSmallModelEntry);
    mgr->fp_small.mdl_id = ResMgr_RegisterModel(res_mgr, res_buf, 0);
    ResMgr_BindModelTex(res_mgr, mgr->fp_small.mdl_id, mgr->fp_small.tex_id);
    res_buf = NARC_GetFileByName(mgr->fp_narc, g_FpSmallCamAnimEntry);
    if (res_buf)
        mgr->fp_small.anim_ids[0] = ResMgr_RegisterAnim(res_mgr, res_buf, 0, 0);
    res_buf = NARC_GetFileByName(mgr->fp_narc, g_FpSmallMatAnimEntry);
    if (res_buf)
        mgr->fp_small.anim_ids[2] = ResMgr_RegisterAnim(res_mgr, res_buf, 2, 0);
}
