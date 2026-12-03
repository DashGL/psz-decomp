// FUN_0201fc30 - readable. matched: src/arm9/FUN_0201fc30.c
/* Compute the 4x4 Maya texture SRT matrix without scale (rotation and translation only). */
#include "psz_sdk_arm_v4.h"

s32 NNSi_G3dCalcTexMtxMayaNoScale(s32 *out_mtx, const NnsV4G3dTexSrtMat *srt)
{
    s32 tex_w = srt->width;
    s32 tex_h = srt->height;
    s32 w_fx = tex_w << NNS_V4_G3D_FX32_SHIFT;
    s32 h_fx = tex_h << NNS_V4_G3D_FX32_SHIFT;
    s32 off_s, off_t, aspect, m10_val;

    NITRO_V4_CpSetDiv32_32(h_fx, w_fx);
    out_mtx[0] = srt->cos_r;
    out_mtx[5] = srt->cos_r;
    aspect = NITRO_V4_CpGetDivResult32();
    out_mtx[1] = (srt->sin_r * aspect) >> NNS_V4_G3D_FX32_SHIFT;

    NITRO_V4_CpSetDiv32_32(w_fx, h_fx);
    tex_w = srt->width;
    tex_h = srt->height;
    off_t = srt->trans_t * tex_h + ((-tex_h) << 11);
    off_s = ((-tex_w) << 11) - srt->trans_s * tex_w;
    out_mtx[12] = SDK_V4_S32(SDK_V4_U64(SDK_V4_S64(srt->cos_r) * off_s - SDK_V4_S64(srt->sin_r) * off_t) >> 8) + (tex_w << 15);
    out_mtx[13] = SDK_V4_S32(SDK_V4_U64(SDK_V4_S64(srt->sin_r) * off_s + SDK_V4_S64(srt->cos_r) * off_t) >> 8) + (srt->height << 15);

    aspect = NITRO_V4_CpGetDivResult32();
    m10_val = (-(srt->sin_r) * aspect) >> NNS_V4_G3D_FX32_SHIFT;
    out_mtx[4] = m10_val;
    return m10_val;
}
