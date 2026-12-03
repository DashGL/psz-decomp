// FUN_020109b8 - readable. matched: src/arm9/FUN_020109b8.c
/* Decrement an SDAT stream player's active refcount and release its hardware channel on 1->0. */
#include "psz_sdk_arm_v4.h"

void NNSi_SndArcStrmDecRefCount(NnsV4SndArcStrmRefPlayer *strm_player)
{
    u32 *ref_ptr = &strm_player->ref_count;
    u32 prev_cnt = *ref_ptr;

    if (!prev_cnt)
        return;
    prev_cnt--;
    *ref_ptr = prev_cnt;
    if (prev_cnt)
        return;
    NNS_V4_SndStrmFreeChannel(strm_player);
}
