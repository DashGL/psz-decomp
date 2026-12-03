// FUN_0201d868 - readable. matched: src/arm9/FUN_0201d868.c
/* Find the active texture-pattern keyframe entry for a material track at the specified frame. */
#include <psz_sdk_arm_v2.h>

NnsV2G3dResTexPatFV *NNSi_G3dGetTexPatKeyFrame(NnsV2G3dResTexPatAnm *tex_pat_anm, u32 track_idx, u32 cur_frame)
{
    NnsV2G3dResTexPatTrack *track = NNSi_G3dGetTexPatDictDataByIdx(tex_pat_anm, track_idx);
    u32 key_idx;
    NnsV2G3dResTexPatFV *fv_table;
    u32 key_count;
    s32 ratio_val = track->ratio_data_frame;

    fv_table = NNS_V2_TEXPAT_FV_TABLE(tex_pat_anm, track->ofs_fv);
    key_idx = (NNS_V2_U32(ratio_val) * cur_frame) >> FX32_SHIFT;
    while (key_idx && fv_table[key_idx].idx_frame >= cur_frame)
        --key_idx;
    key_count = track->num_fv;
    while (key_idx + 1 < key_count && fv_table[key_idx + 1].idx_frame <= cur_frame)
        ++key_idx;
    return &fv_table[key_idx];
}
