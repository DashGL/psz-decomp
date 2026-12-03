// FUN_02018d7c - readable. matched: src/arm9/FUN_02018d7c.c
/* Upload standard and 4x4-compressed texture images (plus 4x4 palette index data) to texture VRAM. */
#include "psz_sdk_arm_v4.h"

void NNS_G3dTexLoad(NnsV4G3dTexResLoad *res_tex, s32 exec_begin_end)
{
    if (exec_begin_end)
        NITRO_V4_GxBeginLoadTex();
    {
        u32 tex_bytes = SDK_V4_U32(res_tex->tex_size) << 3;
        if (tex_bytes) {
            NITRO_V4_GxLoadTex(SDK_V4_ADD_BYTES(res_tex, res_tex->tex_offset),
                               (res_tex->tex_vram_key & 0xffffu) << 3, tex_bytes);
            res_tex->tex_flag |= 1;
        }
    }
    {
        u32 pltt_idx_ofs;
        u32 tex4x4_bytes = SDK_V4_U32(res_tex->tex4x4_size) << 3;
        if (tex4x4_bytes) {
            u32 vram_addr = (res_tex->tex4x4_vram_key & 0xffffu) << 3;
            pltt_idx_ofs = res_tex->tex4x4_pltt_idx_offset;
            NITRO_V4_GxLoadTex(SDK_V4_ADD_BYTES(res_tex, res_tex->tex4x4_offset), vram_addr, tex4x4_bytes);
            NITRO_V4_GxLoadTex(SDK_V4_ADD_BYTES(res_tex, pltt_idx_ofs),
                               NNS_V4_G3D_TEX4X4_PLTT_BASE +
                               ((vram_addr & NNS_V4_G3D_TEX4X4_ADDR_MASK1) >> 1) +
                               ((vram_addr & NNS_V4_G3D_TEX4X4_ADDR_MASK2) >> 2),
                               tex4x4_bytes >> 1);
            res_tex->tex4x4_flag |= 1;
        }
    }
    if (exec_begin_end)
        NITRO_V4_GxEndLoadTex();
}
