// FUN_020c2ad4 - readable. matched: src/arm9/FUN_020c2ad4.c
/* Load a temporary 2D resource bundle, bind it to the renderer target, record metrics, and release. */
#include "psz_upper_v7.h"

void Res2d_LoadAndBindTempBundle(UpperRes2dTarget *target_obj, const void *res_path, u32 render_target, u32 param_a, u32 param_b)
{
    UpperRes2dBundle res_bundle;
    Res2dBundle_Init(&res_bundle);
    Res2dMgr_LoadBundle(Res2dMgr_GetInstance(), &res_bundle, res_path);
    target_obj->param_a = param_a;
    target_obj->param_b = param_b;
    UpperRes2d_SetupRenderer(render_target, res_bundle.cell_bank, res_bundle.char_bank, res_bundle.pal_bank,
                             res_bundle.param_a, res_bundle.param_b, target_obj->param_a, target_obj->param_b);
    target_obj->cell_metric = res_bundle.cell_bank[2];
    target_obj->char_metric = res_bundle.char_bank[4];
    Res2dMgr_ReleaseBundle(Res2dMgr_GetInstance(), &res_bundle);
}
