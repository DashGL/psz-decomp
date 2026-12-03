// FUN_0206bff0 - readable. matched: src/arm9/FUN_0206bff0.c
/* Set all bits in the half-open bit range [bit_start, bit_end) within a 32-bit word bitset. */
#include "psz_nitro_arm_v3.h"

void STD_SetBitRange(u32 *bitset, u32 bit_start, u32 bit_end)
{
    u32 word_idx;
    u32 word_mask;
    u32 end_mask;

    if (bit_start >= bit_end)
        return;
    end_mask = (1u << (bit_end & 31)) - 1;
    do {
        word_idx = bit_start >> 5;
        word_mask = ~0u << (bit_start & 31);
        bit_start = (word_idx + 1) << 5;
        if (bit_end < bit_start)
            word_mask &= end_mask;
        bitset[word_idx] |= word_mask;
    } while (bit_start < bit_end);
}
