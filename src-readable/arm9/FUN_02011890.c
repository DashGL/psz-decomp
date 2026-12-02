// FUN_02011890 - readable. matched: src/arm9/FUN_02011890.c
/* Look up a sequence entry inside a loaded sequence archive, returning NULL if out of range or invalid. */
#include <psz_sdk_arm.h>

NnsSndSeqArcEntry *NNS_SndSeqArcGetSeqInfo(NnsSndSeqArc *seq_arc, s32 seq_idx)
{
    NnsSndSeqArcEntry *seq_entry;

    if (seq_idx < 0)
        return 0;
    if (SDK_ARM_U32(seq_idx) >= seq_arc->count)
        return 0;
    seq_entry = &seq_arc->entries[seq_idx];
    if (seq_entry->offset == NNS_SND_SEQARC_INVALID_OFFSET)
        return 0;
    return seq_entry;
}
