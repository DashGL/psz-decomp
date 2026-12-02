// FUN_0207f078 - readable. matched: src/arm9/FUN_0207f078.c
/* Read a single bit from the BitSet into out_val; return 1 if in range. */
#include <psz_status.h>

int BitSet_GetBit(BitSet *bitset, int *out_val, u32 bit_idx)
{
    u32 word_idx = 0;
    u32 bit_mask = 0;

    if (BitSet_ResolveBit(bitset, &word_idx, &bit_mask, bit_idx)) {
        *out_val = BitSet_WordHasBit(bitset, word_idx, bit_mask);
        return 1;
    }
    return 0;
}
