// FUN_02019280 - readable. matched: src/arm9/FUN_02019280.c
/* Bind a palette VRAM address into every material referenced by a model's palette binding descriptor. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dBindMdlPlttEntry(u8 *mat_block, NnsV4G3dPlttBindDesc *bind_desc,
                              NnsV4G3dResTexPlttCtx *tex_ctx, NnsV4G3dPlttData *pltt_info)
{
    u32 pltt_ofs;
    u32 pltt_base;
    u8 *mat_indices = mat_block + bind_desc->ofs_mat_idx;
    u32 mat_pos;

    pltt_base = SDK_V4_U16(NNSi_V4G3dGetPlttKeyAddr(tex_ctx->pltt_vram_key) >> 3);
    pltt_ofs = pltt_info->offset;
    if (!(pltt_info->flags & 1)) {
        pltt_ofs = SDK_V4_U16(pltt_ofs >> 1);
        pltt_base = SDK_V4_U16(pltt_base >> 1);
    }
    for (mat_pos = 0; mat_pos < bind_desc->num_mat_idx; mat_pos++) {
        u8 *mat_entry = NNSi_V4G3dGetMatByIdxRaw(mat_block, mat_indices[mat_pos]);
        *SDK_V4_U16_PTR(SDK_V4_ADD_BYTES(mat_entry, NNS_V4_G3D_MAT_PLTT_BASE_OFF)) =
            SDK_V4_U16(pltt_ofs + pltt_base);
    }
    bind_desc->bound_flag |= 1;
}
