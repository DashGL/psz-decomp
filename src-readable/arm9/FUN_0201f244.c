// FUN_0201f244 - readable. matched: src/arm9/FUN_0201f244.c
/* Evaluate NSBMA material color animation (diffuse, ambient, specular, emission, alpha) at the current frame. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dAnmCalcNsBma(NnsV4G3dMatAnmResult *out_res, NnsV4G3dAnmObj *anm_obj, s32 mat_idx)
{
    u8 *res_anm = SDK_V4_U8_PTR(anm_obj->res_anm);
    s32 frame_int = SDK_V4_S32(anm_obj->frame) >> NNS_V4_G3D_FX32_SHIFT;
    u32 *track_tbl = SDK_V4_U32_PTR(
        NNSi_V4G3dGetDictDataByIdx(SDK_V4_ADD_BYTES(res_anm, 8), SDK_V4_U16(mat_idx)));
    u32 diff_rgb = NNS_V4_G3dAnmCalcMatColor(res_anm, track_tbl[0], frame_int);
    u32 amb_rgb = NNS_V4_G3dAnmCalcMatColor(res_anm, track_tbl[1], frame_int);
    u32 emis_rgb;
    u32 spec_rgb;
    u32 alpha_val;

    out_res->prm_mat_color0 =
        diff_rgb | (amb_rgb << 16) | (((out_res->prm_mat_color0 & NNS_V4_G3D_MAT_COLOR_BIT15) ? 1 : 0) << 15);
    emis_rgb = NNS_V4_G3dAnmCalcMatColor(res_anm, track_tbl[3], frame_int);
    spec_rgb = NNS_V4_G3dAnmCalcMatColor(res_anm, track_tbl[2], frame_int);
    out_res->prm_mat_color1 =
        spec_rgb | (emis_rgb << 16) | (((out_res->prm_mat_color1 & NNS_V4_G3D_MAT_COLOR_BIT15) ? 1 : 0) << 15);
    alpha_val = NNS_V4_G3dAnmCalcMatAlpha(res_anm, track_tbl[4], frame_int);
    out_res->prm_polygon_attr = (out_res->prm_polygon_attr & ~NNS_V4_G3D_MAT_ALPHA_MASK) | (alpha_val << 16);
}
