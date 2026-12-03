// FUN_0201f834 - readable. matched: src/arm9/FUN_0201f834.c
/* Bind a texture pattern entry by name into a material animation result and update scale ratios. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dAnmTexPatBindTex(NnsV4G3dResTexHeader *res_tex, u32 tex_name, NnsV4G3dMatAnmResult *out_res)
{
    NnsV4G3dResTexData *tex_data;
    u32 vram_ofs;
    u32 tex_w, tex_h;

    if (res_tex)
        tex_data = NNS_V4_G3dGetDictDataByName(&res_tex->dict_tex, SDK_V4_PTR(tex_name));
    else
        tex_data = 0;

    if ((tex_data->tex_image_param & NNS_V4_G3D_TEX_FMT_MASK) != NNS_V4_G3D_TEX_FMT_COMP4X4)
        vram_ofs = (SDK_V4_U32(SDK_V4_U16(res_tex->tex_vram_key_word)) << 3) >> 3;
    else
        vram_ofs = (SDK_V4_U32(SDK_V4_U16(res_tex->tex4x4_vram_key_word)) << 3) >> 3;

    out_res->prm_tex_image &= NNS_V4_G3D_TEX_PARAM_KEEP_MASK;
    out_res->prm_tex_image |= tex_data->tex_image_param + vram_ofs;

    out_res->orig_width = SDK_V4_U16(tex_data->extra_param & NNS_V4_G3D_TEX_DIM_MASK);
    out_res->orig_height = SDK_V4_U16((tex_data->extra_param & (NNS_V4_G3D_TEX_DIM_MASK << NNS_V4_G3D_TEX_HEIGHT_SHIFT)) >> NNS_V4_G3D_TEX_HEIGHT_SHIFT);

    tex_w = tex_data->extra_param & NNS_V4_G3D_TEX_DIM_MASK;
    tex_h = (tex_data->extra_param & (NNS_V4_G3D_TEX_DIM_MASK << NNS_V4_G3D_TEX_HEIGHT_SHIFT)) >> NNS_V4_G3D_TEX_HEIGHT_SHIFT;

    out_res->mag_w = (tex_w != out_res->orig_width)
        ? NITRO_V4_FXDiv(SDK_V4_S32(tex_w << NNS_V4_G3D_FX32_SHIFT), SDK_V4_S32(out_res->orig_width << NNS_V4_G3D_FX32_SHIFT))
        : NNS_V4_G3D_FX32_ONE;

    out_res->mag_h = (tex_h != out_res->orig_height)
        ? NITRO_V4_FXDiv(SDK_V4_S32(tex_h << NNS_V4_G3D_FX32_SHIFT), SDK_V4_S32(out_res->orig_height << NNS_V4_G3D_FX32_SHIFT))
        : NNS_V4_G3D_FX32_ONE;
}
