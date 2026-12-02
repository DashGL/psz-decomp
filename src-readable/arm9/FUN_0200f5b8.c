// FUN_0200f5b8 - readable. matched: src/arm9/FUN_0200f5b8.c
/* Load or fetch the resident memory address of a sequence archive entry from the active sound archive. */
#include <psz_sdk_arm.h>

s32 NNSi_SndArcLoadSeqArc(s32 seq_arc_no, u32 load_flags, void *snd_heap, void *dispose_cb, void **out_addr)
{
    NnsSndArcSeqArcInfo *seq_arc_info = NNS_SndArcGetSeqArcInfo(seq_arc_no);
    void *data_addr;

    if (!seq_arc_info)
        return NNS_SND_ARC_LOAD_ERR_INVALID_ID;
    if (load_flags & NNS_SND_ARC_LOAD_FLAG_SEQARC) {
        data_addr = NNSi_SndArcLoadFile(seq_arc_info->file_id, snd_heap, dispose_cb);
        if (!data_addr)
            return NNS_SND_ARC_LOAD_ERR_NO_MEMORY;
    } else
        data_addr = NNS_SndArcGetFileAddress(seq_arc_info->file_id);
    if (out_addr)
        *out_addr = data_addr;
    return NNS_SND_ARC_LOAD_OK;
}
