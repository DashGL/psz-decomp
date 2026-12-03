// FUN_0201f714 - readable. matched: src/arm9/FUN_0201f714.c
/* Evaluate a texture-SRT animation track and enable texcoord matrix generation on the material result. */
#include <psz_sdk_arm_v2.h>

void NNSi_G3dAnmCalcNsbta(NnsV2G3dMatAnmResult *mat_result, NnsV2G3dAnmObj *anm_obj, s32 data_idx)
{
    NNSi_G3dCalcTexSrtResult(anm_obj->res_anm, NNS_V2_U16(data_idx), anm_obj->frame >> FX32_SHIFT, mat_result);
    mat_result->prm_tex_image = (mat_result->prm_tex_image & ~NNS_G3D_TEXIMAGE_TEXGEN_MASK) | NNS_G3D_TEXIMAGE_TEXGEN_TEXCOORD;
    mat_result->flag |= NNS_G3D_MAT_ANM_FLAG_TEXMTX_VALID;
}
