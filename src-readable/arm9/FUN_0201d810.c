// FUN_0201d810 - readable. matched: src/arm9/FUN_0201d810.c
/* Return the 16-byte texture name entry at index idx from a texture-pattern animation resource. */
#include <psz_sdk_arm_v2.h>

void *NNS_G3dGetTexDataByIdx(NnsV2G3dResTexPatAnm *tex_pat_anm, u32 tex_idx)
{
    if (tex_pat_anm && tex_idx < tex_pat_anm->num_tex)
        return NNS_V2_RES_NAME_ENTRY(tex_pat_anm, tex_pat_anm->ofs_tex_name, tex_idx);
    return 0;
}
