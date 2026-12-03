// FUN_02018e9c - readable. matched: src/arm9/FUN_02018e9c.c
/* Upload texture palette data from a G3D texture resource into texture palette VRAM. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dPlttLoad(NnsV2G3dResTex *res_tex, u32 exec_begin_end)
{
    if (exec_begin_end)
        GX_BeginLoadTexPltt();
    GX_LoadTexPltt(
        NNS_V2_ADD_BYTES(res_tex, res_tex->pltt_data_ofs),
        (res_tex->pltt_vram_key & NNS_G3D_TEX_VRAM_KEY_ADDR_MASK) << NNS_G3D_TEX_VRAM_UNIT_SHIFT,
        NNS_V2_U32(res_tex->pltt_size_unit) << NNS_G3D_TEX_VRAM_UNIT_SHIFT);
    res_tex->pltt_flag |= NNS_G3D_TEX_FLAG_LOADED;
    if (exec_begin_end)
        GX_EndLoadTexPltt();
}
