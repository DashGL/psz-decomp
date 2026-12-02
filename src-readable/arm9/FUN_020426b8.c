// FUN_020426b8 - readable. matched: src/arm9/FUN_020426b8.c
/* Save the current scale vector and start a warp-out transition (warp_mode = 2). */
#include <psz_model3d.h>

void Model3D_BeginWarpOut(Model3D *model)
{
    VecFx32_Assign(MODEL3D_SAVED_SCALE_VEC_PTR(model), MODEL3D_SCALE_VEC_PTR(model));
    model->warp_step = 0;
    model->warp_mode = MODEL3D_WARP_OUT;
}
