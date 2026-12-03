// FUN_0200e0e4 - readable. matched: src/arm9/FUN_0200e0e4.c
/* Unlock any allocated hardware sound channels held by an NNS_SndStrm object and clear its channel fields. */
#include "psz_arm_tail_v1.h"

void NNS_SndStrmFreeChannel(At1NnsSndStrmObj *strm)
{
    u32 ch_mask = strm->ch_bit_flag;

    if (!ch_mask)
        return;
    NNS_SndUnlockChannel(ch_mask);
    strm->ch_bit_flag = 0;
    strm->ch_count = 0;
}
