// FUN_020198f8 - readable. matched: src/arm9/FUN_020198f8.c
/* Lazily compute and return the cached combined base-SRT camera matrix. */
#include <psz_sdk_arm_v2.h>

MtxFx43 *NNS_G3dGlbGetSrtCameraMtx(void)
{
    if (!(g_NnsG3dGlbAlt.flag & NNS_G3D_GLB_FLAG_SRT_CAM_VALID)) {
        NNSi_G3dGlbCalcSrtCameraMtx();
        g_NnsG3dGlbAlt.flag |= NNS_G3D_GLB_FLAG_SRT_CAM_VALID;
    }
    return &g_NnsG3dGlbSrtCameraMtx;
}
