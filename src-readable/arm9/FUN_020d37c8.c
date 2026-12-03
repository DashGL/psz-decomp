// FUN_020d37c8 - readable. matched: src/arm9/FUN_020d37c8.c
/* Compute the signed 16-bit wraparound difference between two GT2 sequence numbers. */
#include "psz_upper_v1.h"

s32 Gti2_CompareSeqNum(u32 seq_a, u32 seq_b)
{
    return UPPER_TO_S16(seq_a - seq_b);
}
