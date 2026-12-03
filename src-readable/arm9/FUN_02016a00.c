// FUN_02016a00 - readable. matched: src/arm9/FUN_02016a00.c
/* Finish a renderer core pass by restoring GX projection matrix (3D) or clearing 2D matrix state. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dRndCoreEndRendering(void)
{
    NnsV2G2dRndCoreInstance *rnd_core = g_NnsG2dCurRndCore;

    if (!rnd_core->surface->is_2d_surface) {
        vu32 *mtx_io = NNS_V2_REG_GX_MTX_IO;
        mtx_io[0] = 0;
        mtx_io[2] = 1;
        mtx_io[0] = 1;
    } else {
        rnd_core->cur_affine_idx = 0;
        g_NnsG2dCurRndCore->mtx_2d = 0;
        g_NnsG2dCurRndCore->affine_params = 0;
    }
    g_NnsG2dCurRndCore = 0;
}
