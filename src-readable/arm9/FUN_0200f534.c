// FUN_0200f534 - readable. matched: src/arm9/FUN_0200f534.c
/* Load an NNS_SndArc sequence file and its associated bank into a sound heap, optionally returning its address. */
#include "psz_arm_tail_v1.h"

int NNSi_SndArcLoadSeqFile(u32 seq_no, u32 load_flags, u32 heap, u32 is_root, u32 *out_addr)
{
    At1NnsSndArcSeqInfo *seq_info = AT1_PTR(NNS_SndArcGetSeqInfo(seq_no));
    s32 status;

    if (!seq_info)
        return 2;
    status = NNSi_SndArcLoadBankInternal(seq_info->bank_no, load_flags, heap, is_root, 0);
    if (status)
        return status;
    if (load_flags & 1) {
        status = NNS_SndArcLoadFile(seq_info->file_id, heap, is_root);
        if (!status)
            return 6;
    } else
        status = NNS_SndArcGetFileAddress(seq_info->file_id);
    if (out_addr)
        *out_addr = status;
    return 0;
}
