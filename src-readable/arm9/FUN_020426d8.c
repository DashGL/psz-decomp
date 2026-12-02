// FUN_020426d8 - readable. matched: src/arm9/FUN_020426d8.c
/* Set both active and saved scale vectors from src_vec unless a warp transition is active. */
#include <psz_model3d.h>

void Model3D_SetScaleVec(Model3DScaleState *model, const u32 *src_vec)
{
    s32 mode = model->warp_mode;
    u32 comp;

    if (mode == MODEL3D_WARP_IN)
        return;
    if (mode == MODEL3D_WARP_OUT)
        return;
    comp = src_vec[0];
    model->scale_x = comp;
    model->saved_scale_x = comp;
    comp = src_vec[1];
    model->scale_y = comp;
    model->saved_scale_y = comp;
    comp = src_vec[2];
    model->scale_z = comp;
    model->saved_scale_z = model->scale_z;
}
