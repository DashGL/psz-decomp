// FUN_02042710 - readable. matched: src/arm9/FUN_02042710.c
/* Set both active and saved scale components unless a warp transition is active. */
#include <psz_model3d.h>

void Model3D_SetScaleXYZ(Model3DScaleState *model, u32 sx, u32 sy, u32 sz)
{
    s32 mode = model->warp_mode;

    if (mode == MODEL3D_WARP_IN)
        return;
    if (mode == MODEL3D_WARP_OUT)
        return;
    model->scale_x = sx;
    model->saved_scale_x = sx;
    model->scale_y = sy;
    model->saved_scale_y = sy;
    model->scale_z = sz;
    model->saved_scale_z = model->scale_z;
}
