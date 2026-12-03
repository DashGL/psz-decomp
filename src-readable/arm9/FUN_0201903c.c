// FUN_0201903c - readable. matched: src/arm9/FUN_0201903c.c
/* Clear texture VRAM parameters and reset magW/magH to 1.0 for every material in a texture binding entry. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dReleaseMdlTexEntry(u8 *mat_block, NnsV4G3dPlttBindDesc *bind_desc)
{
    u8 *mat_indices = mat_block + bind_desc->ofs_mat_idx;
    u32 mat_pos;

    for (mat_pos = 0; mat_pos < bind_desc->num_mat_idx; mat_pos++) {
        NnsV4G3dMatDataTex *mat = NNSi_V4G3dGetMatTexByIdx(mat_block, mat_indices[mat_pos]);
        mat->tex_image_param &= NNS_V4_G3D_TEX_PARAM_KEEP_MASK;
        mat->mag_w = NNS_V4_G3D_FX32_ONE;
        mat->mag_h = NNS_V4_G3D_FX32_ONE;
    }
    bind_desc->bound_flag &= ~1;
}
