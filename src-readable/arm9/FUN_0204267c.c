// FUN_0204267c - readable. matched: src/arm9/FUN_0204267c.c
/* Start a warp-in scale transition by setting initial stretched scale and warp_mode = 3. */
#include <psz_model3d.h>

void Model3D_BeginWarpIn(Model3D *model)
{
    model->draw_flags |= MODEL3D_FLAG_VISIBLE;
    model->warp_step = 0;
    model->scale_x = model->saved_scale_x >> MODEL3D_WARP_MAX_STEP;
    model->scale_y = model->saved_scale_y << 3;
    model->scale_z = model->saved_scale_z >> MODEL3D_WARP_MAX_STEP;
    model->warp_mode = MODEL3D_WARP_IN;
}
