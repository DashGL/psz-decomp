// FUN_02018e94 - readable. matched: src/arm9/FUN_02018e94.c
/* Assign the texture palette VRAM allocation key on a G3D texture resource block. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dPlttSetPlttKey(NnsV2G3dResTex *res_tex, u32 pltt_key)
{
    res_tex->pltt_vram_key = pltt_key;
}
