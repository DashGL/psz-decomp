// FUN_0200fef0 - readable. matched: src/arm9/FUN_0200fef0.c
/* Look up a sequence inside a loaded sound sequence archive and start playback on the handle. */
#include <psz_sdk_arm_v2.h>

s32 NNS_SndArcPlayerStartSeqArc(void *handle, u32 seq_arc_no, u32 entry_idx)
{
    NnsV2SndArcSeqArcInfo *arc_info = NNS_SndArcGetSeqArcInfo(seq_arc_no);
    void *arc_data;
    NnsV2SndSeqArcSeqInfo *seq_info;

    if (!arc_info)
        return 0;
    arc_data = NNS_SndArcGetFileAddress(arc_info->file_id);
    if (!arc_data)
        return 0;
    seq_info = NNS_SndSeqArcGetSeqInfo(arc_data, entry_idx);
    if (!seq_info)
        return 0;
    return NNSi_SndArcPlayerStartSeqArcImpl(
        handle, seq_info->player_no, seq_info->bank_no, seq_info->player_prio,
        seq_info, arc_data, seq_arc_no, entry_idx);
}
