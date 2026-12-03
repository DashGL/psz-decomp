// FUN_0201683c - readable. matched: src/arm9/FUN_0201683c.c
/* Expand a 2x3 2D affine matrix into the active renderer core's 4x3 3D software-sprite matrix. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetRndCoreCurrentMtx3D(const NnsV2G2dMtx23 *mtx_2d)
{
    NnsV2G2dRndCoreInstance *rnd_core = g_NnsG2dCurRndCore;

    rnd_core->mtx_2d = mtx_2d;
    rnd_core->mtx_3d[0] = mtx_2d->m[0];
    rnd_core->mtx_3d[1] = mtx_2d->m[1];
    rnd_core->mtx_3d[2] = 0;
    rnd_core->mtx_3d[3] = mtx_2d->m[2];
    rnd_core->mtx_3d[4] = mtx_2d->m[3];
    rnd_core->mtx_3d[5] = 0;
    rnd_core->mtx_3d[6] = 0;
    rnd_core->mtx_3d[7] = 0;
    rnd_core->mtx_3d[8] = FX32_ONE;
    rnd_core->mtx_3d[9] = mtx_2d->m[4];
    rnd_core->mtx_3d[10] = mtx_2d->m[5];
    rnd_core->mtx_3d[11] = rnd_core->z_for_3d;
}
