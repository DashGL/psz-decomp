// FUN_020191f4 - readable. matched: src/arm9/FUN_020191f4.c
/* Release every bound texture dictionary entry in a model's material set. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dTexReleaseAll(u8 *res_mdl)
{
    u8 *mat_set = NNS_V3_G3dGetMatSet(res_mdl);
    u8 *tex_dict = NNS_V3_G3D_MAT_TEX_DICT(mat_set);
    u32 idx;

    for (idx = 0; idx < NNS_V3_G3D_DICT_COUNT_VOL(tex_dict); idx++) {
        u8 *entry = SDK_V3_U8_PTR(NNS_V3_G3dGetDictDataRaw(tex_dict, idx));
        if (entry[3] & 1)
            NNSi_G3dTexReleaseEntry(mat_set, entry);
    }
}
