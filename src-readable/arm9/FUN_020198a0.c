// FUN_020198a0 - readable. matched: src/arm9/FUN_020198a0.c
/* Compute the combined base-SRT camera matrix and its inverse in G3D global state. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dGlbCalcSrtCameraMtx(void)
{
    MTX_Concat43(&g_NnsG3dGlbBaseMtx, &g_NnsG3dGlbCameraMtx, &g_NnsG3dGlbSrtCameraMtx);
    MTX_ScaleApply43(
        &g_NnsG3dGlbSrtCameraMtx, &g_NnsG3dGlbSrtCameraMtx,
        g_NnsG3dGlb.base_scale.x, g_NnsG3dGlb.base_scale.y, g_NnsG3dGlb.base_scale.z);
    MTX_Inverse43(&g_NnsG3dGlbSrtCameraMtx, &g_NnsG3dGlbInvSrtCameraMtx);
}
