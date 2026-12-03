// FUN_02018eec - readable. matched: src/arm9/FUN_02018eec.c
/* Detach and return the texture palette VRAM key from a G3D texture resource block. */
#include <psz_sdk_arm_v2.h>

u32 NNS_G3dPlttReleasePlttKey(NnsV2G3dResTex *res_tex)
{
    u32 prev_key;

    res_tex->pltt_flag &= ~NNS_G3D_TEX_FLAG_LOADED;
    prev_key = res_tex->pltt_vram_key;
    res_tex->pltt_vram_key = 0;
    return prev_key;
}
