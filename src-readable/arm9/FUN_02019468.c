// FUN_02019468 - readable. matched: src/arm9/FUN_02019468.c
/* Clear the bound flag bit on every palette dictionary entry in a model's material set. */
#include <psz_sdk_arm_v3.h>

void NNS_G3dPlttClearAllBoundFlags(u8 *res_mdl)
{
    u8 *mat_set = NNS_V3_G3dGetMatSet(res_mdl);
    u8 *pltt_dict = NNS_V3_G3D_MAT_PLTT_DICT(mat_set);
    u32 idx;

    for (idx = 0; idx < NNS_V3_G3D_DICT_COUNT_VOL(pltt_dict); idx++) {
        u8 *entry = SDK_V3_U8_PTR(NNS_V3_G3dGetDictDataRaw(pltt_dict, idx));
        if (entry[3] & 1)
            entry[3] &= ~1u;
    }
}
