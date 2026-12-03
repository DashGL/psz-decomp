// FUN_020168a4 - readable. matched: src/arm9/FUN_020168a4.c
/* Bind the current 2D transform matrix and OAM affine parameter handle on the active renderer core. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dSetRndCoreCurrentMtx2D(const NnsV2G2dMtx23 *mtx_2d, u32 affine_params)
{
    NnsV2G2dRndCoreInstance *rnd_core = g_NnsG2dCurRndCore;

    rnd_core->mtx_2d = mtx_2d;
    rnd_core->affine_params = affine_params;
}
