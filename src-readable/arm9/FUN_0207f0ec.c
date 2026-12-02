// FUN_0207f0ec - readable. matched: src/arm9/FUN_0207f0ec.c
/* Clear a bit in the BitSet and decrement set_count if it was previously set. */
#include <psz_status.h>

void BitSet_ClearBit(BitSet *bitset, u32 bit_idx)
{
    u32 word_idx = 0;
    u32 bit_mask = 0;

    if (BitSet_ResolveBit(bitset, &word_idx, &bit_mask, bit_idx)) {
        u32 *word_ptr = bitset->words + word_idx;

        if (*word_ptr & bit_mask) {
            *word_ptr &= ~bit_mask;
            if (bitset->set_count)
                bitset->set_count--;
        }
    }
}
