// FUN_02019784 - readable. matched: src/arm9/FUN_02019784.c
/* Flush NNS_G3dGlb projection, camera, matrix mode, and lighting state to the GE FIFO. */
#include "psz_sdk_arm_v4.h"

u32 NNS_G3dGlbFlushP(void)
{
    u32 mtx_mode;

    NNS_V4_G3dGeBufferOP_N(NNS_V4_G3D_GLB_OP_PROJ_LOAD, g_NnsV4G3dGlbProjCmd, NNS_V4_G3D_GLB_PROJ_WORDS);
    NNS_V4_G3dGeBufferOP_N(NNS_V4_G3D_GLB_OP_CAM_MULT, g_NnsV4G3dGlbCamCmd, NNS_V4_G3D_GLB_CAM_WORDS);
    mtx_mode = G3_MTXMODE_POSITION_VECTOR;
    NNS_V4_G3dGeBufferOP_N(NNS_V4_G3D_GLB_OP_MTX_MODE, &mtx_mode, 1);
    NNS_V4_G3dGeBufferOP_N(NNS_V4_G3D_GLB_OP_LIGHT_ENV, g_NnsV4G3dGlbLightCmd, NNS_V4_G3D_GLB_LIGHT_WORDS);
    g_NnsV4G3dGlb.flags = (g_NnsV4G3dGlb.flags & ~1u) | 2u;
    return SDK_V4_U32(&g_NnsV4G3dGlb);
}
