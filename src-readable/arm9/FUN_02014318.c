// FUN_02014318 - readable. matched: src/arm9/FUN_02014318.c
/* Zero-initialize a 2D renderer surface descriptor and install the four default rendering callbacks. */
#include "psz_sdk_arm_v4.h"

u32 NNS_G2dInitRndCoreSurface(NnsV4G2dRndSurfaceInit *surface)
{
    NNS_V4_MI_FILL16(0, surface, NNS_V4_G2D_RND_SURFACE_SIZE);
    surface->active = 1;
    surface->surface_type = NNS_V4_G2D_SURFACE_TYPE_NONE;
    surface->cb_before_cell = SDK_V4_U32(g_NnsV4G2dDefaultCb0);
    surface->cb_after_cell = SDK_V4_U32(g_NnsV4G2dDefaultCb1);
    surface->cb_before_oam = SDK_V4_U32(g_NnsV4G2dDefaultCb2);
    surface->cb_after_oam = SDK_V4_U32(g_NnsV4G2dDefaultCb3);
    return SDK_V4_U32(g_NnsV4G2dDefaultCb3);
}
