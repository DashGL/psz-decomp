// FUN_02018e34 - readable. matched: src/arm9/FUN_02018e34.c
/* Detach and return normal and 4x4 VRAM texture keys from a G3D texture block, clearing loaded flags. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dTexReleaseTexKey(NnsV2G3dResTex *res_tex, u32 *out_tex_key, u32 *out_tex4x4_key)
{
    if (out_tex_key) {
        res_tex->tex_flag &= ~NNS_G3D_TEX_FLAG_LOADED;
        *out_tex_key = res_tex->tex_vram_key;
        res_tex->tex_vram_key = 0;
    }
    if (out_tex4x4_key) {
        res_tex->tex4x4_flag &= ~NNS_G3D_TEX_FLAG_LOADED;
        *out_tex4x4_key = res_tex->tex4x4_vram_key;
        res_tex->tex4x4_vram_key = 0;
    }
}
