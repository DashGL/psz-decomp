// FUN_020a0878 - readable. matched: src/arm9/FUN_020a0878.c
//
// Resets and loads the pair of NARC archives for a cutscene model and
// animation index (0..11), registers both resources with the 3D graphics
// context, binds the animation object, and switches draw mode to 6.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CutsceneModel_LoadArchives(FcCutsceneModel *model, int anim_idx)
{
    FcGfx3dCtx *gfx;
    NARCArchive *arc;

    model->reset_resources();
    if (anim_idx < 0 || anim_idx >= 12)
        return;
    arc = FC_AS_NARC(psz_new(0x84));
    if (arc)
        arc = NARC_Ctor(arc, FC_CutsceneArcNames[0], 0);
    model->model_arc = arc;
    arc = FC_AS_NARC(psz_new(0x84));
    if (arc)
        arc = NARC_Ctor(arc, FC_CutsceneArcNames[1], 0);
    model->anim_arc = arc;
    gfx = FC_GFX_CTX_PTR;
    if (!gfx)
        return;
    if (model->model_res_id == 0xffff && model->model_arc) {
        if (!model->model_loaded)
            model->model_loaded = NARC_LoadSync(model->model_arc, FC_CutsceneArcNames[2], 0);
        if (model->model_loaded)
            model->model_res_id = FC_GfxRegisterModelRes(gfx, NARC_GetFileByIndex(model->model_arc, 0), 0);
    }
    if (model->anim_res_id == 0xffff && model->anim_arc) {
        if (!model->anim_loaded)
            model->anim_loaded = NARC_LoadSync(model->anim_arc, FC_CutsceneAnimPaths[anim_idx], 0);
        if (model->anim_loaded)
            model->anim_res_id = FC_GfxRegisterAnimRes(gfx, NARC_GetFileByIndex(model->anim_arc, 0), 0, 0);
    }
    if (!model->anim_obj)
        model->anim_obj = FC_GfxCreateAnimObj(gfx, model->model_res_id, 0, model->anim_res_id);
    FC_GfxBindAnimSlot(gfx, model->anim_obj, model->anim_res_id, 0xffff);
    if (model->saved_draw_mode == 9)
        model->saved_draw_mode = gfx->draw_mode;
    gfx->draw_mode = 6;
}

#ifdef __cplusplus
}
#endif
