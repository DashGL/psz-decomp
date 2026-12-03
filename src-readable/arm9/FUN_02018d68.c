// FUN_02018d68 - readable. matched: src/arm9/FUN_02018d68.c
/* Assign non-zero normal and 4x4 compressed texture VRAM allocation keys on a G3D texture block. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dTexSetTexKey(NnsV2G3dResTex *res_tex, u32 tex_key, u32 tex4x4_key)
{
    if (tex_key)
        res_tex->tex_vram_key = tex_key;
    if (tex4x4_key)
        res_tex->tex4x4_vram_key = tex4x4_key;
}
