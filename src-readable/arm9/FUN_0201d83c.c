// FUN_0201d83c - readable. matched: src/arm9/FUN_0201d83c.c
/* Return the 16-byte palette name entry at index idx from a texture-pattern animation resource. */
#include <psz_sdk_arm_v2.h>

void *NNS_G3dGetPlttDataByIdx(NnsV2G3dResTexPatAnm *tex_pat_anm, u32 pltt_idx)
{
    if (tex_pat_anm && pltt_idx < tex_pat_anm->num_pltt)
        return NNS_V2_RES_NAME_ENTRY(tex_pat_anm, tex_pat_anm->ofs_pltt_name, pltt_idx);
    return 0;
}
