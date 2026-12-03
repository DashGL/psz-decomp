// FUN_0201fb28 - readable. matched: src/arm9/FUN_0201fb28.c
/* Compute the 4x4 Maya texture SRT matrix (with scale, rotation, and translation) using the hardware divider. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dCalcTexMtxMaya(s32 *out_mtx, const NnsV4G3dTexSrtMat *srt)
{
    s32 w_fx = srt->width << NNS_V4_G3D_FX32_SHIFT;
    s32 h_fx = srt->height << NNS_V4_G3D_FX32_SHIFT;
    s32 cos_r, sin_r, scale_s, scale_t;
    s32 r00, r01, r10, r11;
    s32 off_s, off_t;

    NITRO_V4_CpSetDiv32_32(h_fx, w_fx);

    cos_r = srt->cos_r;
    scale_s = srt->scale_s;
    sin_r = srt->sin_r;
    scale_t = srt->scale_t;

    r00 = SDK_V4_S32((SDK_V4_S64(scale_s) * cos_r) >> NNS_V4_G3D_FX32_SHIFT);
    r10 = SDK_V4_S32((SDK_V4_S64(scale_s) * sin_r) >> NNS_V4_G3D_FX32_SHIFT);
    r11 = SDK_V4_S32((SDK_V4_S64(scale_t) * cos_r) >> NNS_V4_G3D_FX32_SHIFT);
    r01 = SDK_V4_S32((SDK_V4_S64(scale_t) * sin_r) >> NNS_V4_G3D_FX32_SHIFT);

    out_mtx[0] = r00;
    out_mtx[5] = r11;
    out_mtx[1] = (r01 * NITRO_V4_CpGetDivResult32()) >> NNS_V4_G3D_FX32_SHIFT;

    NITRO_V4_CpSetDiv32_32(w_fx, h_fx);

    off_s = (-SDK_V4_S32(srt->width) << 11) - srt->trans_s * srt->width;
    off_t = srt->trans_t * srt->height + (-SDK_V4_S32(srt->height) << 11);

    out_mtx[12] = SDK_V4_S32((SDK_V4_S64(r00) * off_s - SDK_V4_S64(r10) * off_t) >> 8) + (SDK_V4_S32(srt->width) << 15);
    out_mtx[13] = SDK_V4_S32((SDK_V4_S64(r01) * off_s + SDK_V4_S64(r11) * off_t) >> 8) + (SDK_V4_S32(srt->height) << 15);
    out_mtx[4] = (-r10 * NITRO_V4_CpGetDivResult32()) >> NNS_V4_G3D_FX32_SHIFT;
}
