// FUN_0207f0b4 - readable. matched: src/arm9/FUN_0207f0b4.c
/* Set a bit in the BitSet and increment set_count if it was previously clear. */
#include <psz_status.h>

void BitSet_SetBit(BitSet *bitset, u32 bit_idx)
{
    u32 word_idx = 0;
    u32 bit_mask = 0;

    if (BitSet_ResolveBit(bitset, &word_idx, &bit_mask, bit_idx)) {
        u32 *word_ptr = bitset->words + word_idx;

        if (!(*word_ptr & bit_mask)) {
            *word_ptr |= bit_mask;
            bitset->set_count++;
        }
    }
}
