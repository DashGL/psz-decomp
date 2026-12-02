// FUN_02034690 - readable. matched: src/arm9/FUN_02034690.c
/* Initialize stage camera parameters with default frustum values and identity view matrix. */
#include <psz_stage_v2.h>

StageCamParam *StageCamParam_Ctor(StageCamParam *cam)
{
    cam->vtable = g_StageCamParamVtable;
    cam->fov_sin = STAGE_CAM_DEF_FOV_SIN;
    cam->fov_cos = STAGE_CAM_DEF_FOV_COS;
    cam->aspect = STAGE_CAM_DEF_ASPECT;
    cam->near_clip = FX32_ONE;
    cam->far_clip = STAGE_CAM_DEF_FAR;
    cam->zero_a[0] = 0;
    cam->zero_a[1] = 0;
    cam->zero_a[2] = 0;
    cam->zero_a[3] = 0;
    cam->offset_z = STAGE_CAM_DEF_OFFSET;
    cam->zero_b[0] = 0;
    cam->zero_b[1] = 0;
    cam->zero_b[2] = 0;
    cam->zero_b[3] = 0;
    MTX_Identity43_(&cam->view_mtx);
    return cam;
}
