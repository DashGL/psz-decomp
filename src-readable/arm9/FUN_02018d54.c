// FUN_02018d54 - readable. matched: src/arm9/FUN_02018d54.c
/* Return the VRAM byte size required by 4x4 compressed textures in a G3D texture resource block. */
#include <psz_sdk_arm_v2.h>

u32 NNS_G3dTex4x4GetRequiredSize(const NnsV2G3dResTex *res_tex)
{
    return res_tex ? NNS_V2_U32(res_tex->tex4x4_size_unit) << NNS_G3D_TEX_VRAM_UNIT_SHIFT : 0;
}
