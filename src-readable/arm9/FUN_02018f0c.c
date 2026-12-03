// FUN_02018f0c - readable. matched: src/arm9/FUN_02018f0c.c
/* Bind a texture dictionary entry's VRAM offset and scale ratios onto every referencing NNS_G3d material. */
#include "psz_arm_tail_v1.h"

void NNS_G3dBindMdlTexEntry(At1G3dResMatFull *mat, At1G3dTexToMatBind *bind,
                            const At1G3dResTex *tex, const At1G3dDictTexData *tex_data)
{
    u32 vram_offset;
    u32 idx;
    u8 *mat_idx_array = AT1_G3D_MAT_IDX_ARRAY(mat, bind);

    if ((tex_data->tex_image_param & 0x1c000000u) != 0x14000000u)
        vram_offset = AT1_U16(tex->tex_info.vram_key) & ~0xe0000000u;
    else
        vram_offset = AT1_U16(tex->tex4x4_info.vram_key) & ~0xe0000000u;

    for (idx = 0; idx < bind->num_idx; ++idx) {
        At1G3dResMatData *mat_data = At1_G3dGetMatDataByIdx(mat, mat_idx_array[idx]);
        u32 tex_w, tex_h;

        mat_data->tex_image_param |= tex_data->tex_image_param + vram_offset;
        tex_w = tex_data->extra_param & 0x7ff;
        tex_h = (tex_data->extra_param & (0x7ff << 11)) >> 11;
        if (tex_w == mat_data->orig_width)
            mat_data->mag_w = 4096;
        else
            mat_data->mag_w = AT1_FX_Div(tex_w << 12, mat_data->orig_width << 12);
        if (tex_h == mat_data->orig_height)
            mat_data->mag_h = 4096;
        else
            mat_data->mag_h = AT1_FX_Div(tex_h << 12, mat_data->orig_height << 12);
    }
    bind->flag |= 1;
}
