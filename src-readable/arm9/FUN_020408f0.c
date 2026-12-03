// FUN_020408f0 - readable. matched: src/arm9/FUN_020408f0.c
/* Construct an orbital camera (variant B) with default pitch 0x800 and distance 0x5000, computing initial eye/up vectors. */
#include "psz_game_v9.h"

void *OrbitCamera_CtorB(G9OrbitCamera *cam)
{
    s32 idx_x, idx_y, idx_z;
    s32 sin_y, cos_y, cos_x, sin_x, sin_z;
    G9CameraBase_Ctor(cam);
    cam->vtable = g_G9OrbitCamVtable;
    cam->state_flag = 0;
    cam->rot_x = G9_CAM_DEFAULT_PITCH;
    cam->rot_y = 0;
    cam->rot_z = 0;
    cam->distance = G9_CAM_DEFAULT_DIST;
    cam->focus_x = 0;
    cam->focus_y = 0;
    cam->focus_z = 0;
    cam->roll_mode = 0;
    idx_x = (cam->rot_x >> 4) * 2;
    idx_y = (cam->rot_y >> 4) * 2;
    sin_y = g_G9TrigTable[idx_y];
    cos_y = g_G9TrigTable[idx_y + 1];
    idx_z = (cam->rot_z >> 4) * 2;
    cos_x = g_G9TrigTable[idx_x + 1];
    cam->pos_x = (cos_x * cam->distance) >> FX32_SHIFT;
    sin_x = g_G9TrigTable[idx_x];
    cam->pos_y = (sin_x * cam->distance) >> FX32_SHIFT;
    cam->pos_z = (cos_x * cam->distance) >> FX32_SHIFT;
    cam->pos_x = (cam->target_x + cam->pos_x * sin_y) >> FX32_SHIFT;
    cam->pos_y = cam->pos_y + cam->target_y;
    cam->pos_z = (cam->target_z + cam->pos_z * cos_y) >> FX32_SHIFT;
    sin_z = g_G9TrigTable[idx_z];
    cam->up_x = G9_FX_MUL_ROUND(sin_z, cos_y);
    cam->up_y = g_G9TrigTable[idx_z + 1];
    cam->up_z = -G9_FX_MUL_ROUND(sin_z, sin_y);
    cam->target_x = cam->focus_x;
    cam->target_z = cam->focus_z;
    cam->pos_x += cam->focus_x;
    cam->pos_y += cam->focus_y;
    cam->pos_z += cam->focus_z;
    return cam;
}
