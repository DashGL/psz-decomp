// FUN_0201fed8 - readable. matched: src/arm9/FUN_0201fed8.c
/* Compute the 4x4 Maya texture SRT matrix for rotation only (identity scale, zero translation). */
#include "psz_sdk_arm_v4.h"

s32 NNSi_G3dCalcTexMtxMayaRotOnly(s32 *out_mtx, const NnsV4G3dTexSrtMat *srt)
{
    u32 tex_w = srt->width, tex_h = srt->height;
    u32 w_fx = tex_w << NNS_V4_G3D_FX32_SHIFT, h_fx = tex_h << NNS_V4_G3D_FX32_SHIFT;
    s32 half_w, half_h, aspect, m_elem, sin_val, cos_val;
    u64 tx_acc;

    NITRO_V4_CpSetDiv32_32(SDK_V4_S32(h_fx), SDK_V4_S32(w_fx));
    out_mtx[0] = srt->cos_r;
    out_mtx[5] = srt->cos_r;
    aspect = NITRO_V4_CpGetDivResult32();
    m_elem = SDK_V4_S32(SDK_V4_U32(SDK_V4_S32(srt->sin_r)) * SDK_V4_U32(aspect)) >> NNS_V4_G3D_FX32_SHIFT;
    out_mtx[1] = m_elem;
    NITRO_V4_CpSetDiv32_32(SDK_V4_S32(w_fx), SDK_V4_S32(h_fx));
    tex_w = srt->width;
    tex_h = srt->height;
    half_w = (-SDK_V4_S32(tex_w)) << 11;
    half_h = (-SDK_V4_S32(tex_h)) << 11;
    cos_val = srt->cos_r;
    sin_val = srt->sin_r;
    tx_acc = SDK_V4_U64(SDK_V4_S64(cos_val) * half_w) - SDK_V4_U64(SDK_V4_S64(sin_val) * half_h);
    out_mtx[12] = SDK_V4_U32(tx_acc >> 8) + (tex_w << 15);
    out_mtx[13] = SDK_V4_U32((SDK_V4_U64(SDK_V4_S64(srt->sin_r) * half_w) + SDK_V4_U64(SDK_V4_S64(srt->cos_r) * half_h)) >> 8)
        + (srt->height << 15);
    aspect = NITRO_V4_CpGetDivResult32();
    m_elem = SDK_V4_S32((0u - SDK_V4_U32(SDK_V4_S32(srt->sin_r))) * SDK_V4_U32(aspect)) >> NNS_V4_G3D_FX32_SHIFT;
    out_mtx[4] = m_elem;
    return m_elem;
}
