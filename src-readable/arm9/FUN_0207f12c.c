// FUN_0207f12c - readable. matched: src/arm9/FUN_0207f12c.c
/* Validate bit_idx against the BitSet and output its word index and bit mask. */
#include <psz_status.h>

int BitSet_ResolveBit(BitSet *bitset, u32 *out_word, u32 *out_mask, u32 bit_idx)
{
    if (!bitset->words)
        return 0;
    if (bitset->bit_cap <= bit_idx)
        return 0;
    *out_word = bit_idx >> BITSET_WORD_SHIFT;
    *out_mask = 1u << (bit_idx & BITSET_BIT_MASK);
    return 1;
}
