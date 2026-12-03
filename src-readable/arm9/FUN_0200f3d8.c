// FUN_0200f3d8 - readable. matched: src/arm9/FUN_0200f3d8.c
/* Load an SDAT sequence and all its dependent resources into a sound heap, returning 1 on success. */
#include "psz_sdk_arm_v4.h"

u32 NNS_SndArcLoadSeq(u32 seq_no, u32 snd_heap)
{
    return NNS_V4_SndArcLoadSeqFile(seq_no, NNS_V4_SND_ARC_LOAD_ALL, snd_heap, 1, 0) == 0;
}
