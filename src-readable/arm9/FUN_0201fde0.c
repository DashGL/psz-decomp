// FUN_0201fde0 - readable. matched: src/arm9/FUN_0201fde0.c
/* Compute the 4x4 Maya texture SRT matrix with scale and rotation (zero translation). */
#include "psz_sdk_arm_v4.h"

s32 NNSi_G3dCalcTexMtxMayaNoTrans(s32 *out_mtx, const NnsV4G3dTexSrtMat *srt)
{
    u32 tex_w = srt->width, tex_h = srt->height;
    u32 w_fx = tex_w << FX32_SHIFT, h_fx = tex_h << FX32_SHIFT;
    s32 half_w, half_h, aspect, m10_val, sin_r, cos_r, scale_s, scale_t, r10, r00, r01, r11;
    u64 tx_acc;

    NITRO_V4_CpSetDiv32_32(SDK_V4_S32(h_fx), SDK_V4_S32(w_fx));
    cos_r = srt->cos_r;
    scale_s = srt->scale_s;
    sin_r = srt->sin_r;
    scale_t = srt->scale_t;
    r00 = SDK_V4_S32(SDK_V4_U64(SDK_V4_S64(scale_s) * cos_r) >> FX32_SHIFT);
    r10 = SDK_V4_S32(SDK_V4_U64(SDK_V4_S64(scale_s) * sin_r) >> FX32_SHIFT);
    r11 = SDK_V4_S32(SDK_V4_U64(SDK_V4_S64(scale_t) * cos_r) >> FX32_SHIFT);
    r01 = SDK_V4_S32(SDK_V4_U64(SDK_V4_S64(scale_t) * sin_r) >> FX32_SHIFT);
    out_mtx[0] = r00;
    out_mtx[5] = r11;
    aspect = NITRO_V4_CpGetDivResult32();
    out_mtx[1] = SDK_V4_S32(SDK_V4_U32(r01) * SDK_V4_U32(aspect)) >> FX32_SHIFT;
    NITRO_V4_CpSetDiv32_32(SDK_V4_S32(w_fx), SDK_V4_S32(h_fx));
    tex_w = srt->width;
    tex_h = srt->height;
    half_w = (-SDK_V4_S32(tex_w)) << 11;
    half_h = (-SDK_V4_S32(tex_h)) << 11;
    tx_acc = SDK_V4_U64(SDK_V4_S64(r00) * half_w) - SDK_V4_U64(SDK_V4_S64(r10) * half_h);
    out_mtx[12] = SDK_V4_U32(tx_acc >> 8) + (tex_w << 15);
    tex_h = srt->height;
    tx_acc = SDK_V4_U64(SDK_V4_S64(r01) * half_w) + SDK_V4_U64(SDK_V4_S64(r11) * half_h);
    out_mtx[13] = SDK_V4_U32(tx_acc >> 8) + (tex_h << 15);
    aspect = NITRO_V4_CpGetDivResult32();
    m10_val = SDK_V4_S32((0u - SDK_V4_U32(r10)) * SDK_V4_U32(aspect)) >> FX32_SHIFT;
    out_mtx[4] = m10_val;
    return m10_val;
}
