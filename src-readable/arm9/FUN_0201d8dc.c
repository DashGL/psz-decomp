// FUN_0201d8dc - readable. matched: src/arm9/FUN_0201d8dc.c
/* Return the dictionary data track record at track_idx in a texture-pattern animation resource. */
#include <psz_sdk_arm_v2.h>

NnsV2G3dResTexPatTrack *NNSi_G3dGetTexPatDictDataByIdx(NnsV2G3dResTexPatAnm *tex_pat_anm, u32 track_idx)
{
    u8 *dict_base = NNS_V2_RES_DICT_BASE(tex_pat_anm);

    if (dict_base && track_idx < tex_pat_anm->dict_num_entry) {
        u16 *dict_table = NNS_V2_PTR(NNS_V2_RES_DICT_TABLE(dict_base, tex_pat_anm));
        u32 entry_stride = *dict_table;
        return NNS_V2_RES_DICT_ENTRY(dict_table, entry_stride, track_idx);
    }
    return 0;
}
