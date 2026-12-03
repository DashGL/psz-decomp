// FUN_0201fd18 - readable. matched: src/arm9/FUN_0201fd18.c
/* Build a 2D texture-coordinate SRT matrix without rotation using Maya UV origin conventions. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dCalcTexMtx_MayaNoRot(NnsV2G3dTexMtxWork *out_mtx, const NnsV2G3dTexMtxWork *src_srt)
{
    out_mtx->m00 = src_srt->scale_s;
    out_mtx->m11 = src_srt->scale_t;
    out_mtx->m01 = 0;
    {
        u16 tex_w = src_srt->tex_width;
        fx32 pos_s = src_srt->trans_s;
        u16 tex_h = src_srt->tex_height;
        s32 ofs_s = (-NNS_V2_S32(tex_w) << 11) - pos_s * tex_w;
        fx32 pos_t = src_srt->trans_t;
        s32 ofs_t = pos_t * tex_h + (-NNS_V2_S32(tex_h) << 11);
        out_mtx->m30 = NNS_V2_S32((NNS_V2_S64(src_srt->scale_s) * ofs_s) >> 8) + (tex_w << 15);
        out_mtx->m31 = NNS_V2_S32((NNS_V2_S64(src_srt->scale_t) * ofs_t) >> 8) + (src_srt->tex_height << 15);
    }
    out_mtx->m10 = 0;
}
