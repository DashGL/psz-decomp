// FUN_02019630 - readable. matched: src/arm9/FUN_02019630.c
/* Initialize the global NNS_G3dGlb command packet, matrices, default lighting, material, and camera vectors. */
#include "psz_sdk_arm_v4.h"

NnsV4G3dGlb *NNS_G3dGlbInit(void)
{
    NnsV4G3dGlb *glb = &g_NnsV4G3dGlb;

    glb->cmd_mtx_mode_proj = NNS_V4_G3D_GLB_CMD_MTX_PROJ;
    glb->proj_mtx_mode = G3_MTXMODE_PROJECTION;
    glb->cam_mtx_mode = G3_MTXMODE_POSITION_VECTOR;
    glb->cmd_light_vec = NNS_V4_G3D_GLB_CMD_LIGHT_VEC;
    glb->cmd_mat_color = NNS_V4_G3D_GLB_CMD_MAT_COLOR;
    glb->cmd_light_color = NNS_V4_G3D_GLB_CMD_LIGHT_COLOR;
    glb->cmd_base_srt = NNS_V4_G3D_GLB_CMD_BASE_SRT;
    NITRO_V4_MtxIdentity43(glb->cam_mtx);
    NITRO_V4_MtxIdentity44(glb->proj_mtx);
    glb->light_vec[0] = NNS_V4_G3D_GLB_LIGHT_VEC0;
    glb->light_vec[1] = NNS_V4_G3D_GLB_LIGHT_VEC1;
    glb->light_vec[2] = NNS_V4_G3D_GLB_LIGHT_VEC2;
    glb->light_vec[3] = NNS_V4_G3D_GLB_LIGHT_VEC3;
    glb->mat_color0 = NNS_V4_G3D_GLB_MAT_DEF_COLOR;
    glb->mat_color1 = NNS_V4_G3D_GLB_MAT_DEF_COLOR;
    glb->poly_attr = NNS_V4_G3D_GLB_POLY_ATTR_DEF;
    glb->viewport = NNS_V4_G3D_GLB_VIEWPORT_DEF;
    glb->light_color[0] = NNS_V4_G3D_GLB_LIGHT_COL0;
    glb->light_color[1] = NNS_V4_G3D_GLB_LIGHT_COL1;
    glb->light_color[2] = NNS_V4_G3D_GLB_LIGHT_COL2;
    glb->light_color[3] = NNS_V4_G3D_GLB_LIGHT_COL3;
    glb->base_trans[0] = 0;
    glb->base_trans[1] = 0;
    glb->base_trans[2] = 0;
    NITRO_V4_MtxIdentity33(glb->base_rot);
    glb->base_scale[0] = FX32_ONE;
    glb->base_scale[1] = FX32_ONE;
    glb->base_scale[2] = FX32_ONE;
    glb->reserved_f8 = 0;
    glb->flags = 0;
    glb->cam_pos[2] = 0;
    glb->cam_pos[1] = 0;
    glb->cam_pos[0] = 0;
    glb->cam_up[2] = 0;
    glb->cam_up[0] = 0;
    glb->cam_up[1] = FX32_ONE;
    glb->cam_target[1] = 0;
    glb->cam_target[0] = 0;
    glb->cam_target[2] = NNS_V4_G3D_FX32_NEG_ONE;
    return glb;
}
