// FUN_02019930 - readable. matched: src/arm9/FUN_02019930.c
/* Lazily compute and return the cached inverse of the combined base-SRT camera matrix. */
#include <psz_sdk_arm_v2.h>

MtxFx43 *NNS_G3dGlbGetInvSrtCameraMtx(void)
{
    if (!(g_NnsG3dGlb.flag & NNS_G3D_GLB_FLAG_SRT_CAM_VALID)) {
        NNSi_G3dGlbCalcSrtCameraMtx();
        g_NnsG3dGlb.flag |= NNS_G3D_GLB_FLAG_SRT_CAM_VALID;
    }
    return &g_NnsG3dGlbInvSrtCameraMtx;
}
