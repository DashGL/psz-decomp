// FUN_0207f154 - readable. matched: src/arm9/FUN_0207f154.c
/* Allocate and zero the backing word buffer for bit_cap bits if unallocated. */
#include <psz_status.h>

void BitSet_Alloc(BitSet *bitset, u32 bit_cap)
{
    if (!bitset->words) {
        u32 word_cnt;

        bitset->bit_cap = bit_cap;
        word_cnt = ((bit_cap - 1) >> BITSET_WORD_SHIFT) + 1;
        bitset->word_count = word_cnt;
        bitset->words = psz_new_array(word_cnt * BITSET_WORD_BYTES);
        BitSet_ClearAll(bitset);
    }
}
