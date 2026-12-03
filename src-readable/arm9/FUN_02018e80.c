// FUN_02018e80 - readable. matched: src/arm9/FUN_02018e80.c
/* Return the VRAM byte size required by texture palettes in a G3D texture resource block. */
#include <psz_sdk_arm_v2.h>

u32 NNS_G3dPlttGetRequiredSize(const NnsV2G3dResTex *res_tex)
{
    return res_tex ? NNS_V2_U32(res_tex->pltt_size_unit) << NNS_G3D_TEX_VRAM_UNIT_SHIFT : 0;
}
