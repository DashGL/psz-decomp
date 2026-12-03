// FUN_0202a1c4 - readable. matched: src/arm9/FUN_0202a1c4.c
/* Increment an 8-byte big-endian SSL record sequence number given a pointer past its last byte. */
#include "psz_nns_arm_v3.h"

void CPSi_SslIncrementSeqNum(u8 *seq_end)
{
    s32 rem = 8;

    do {
        u32 next_byte = (*--seq_end + 1) & 0xff;
        *seq_end = NNS3_U8(next_byte);
        if (next_byte)
            return;
    } while (--rem);
}
