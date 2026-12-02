// FUN_0207f178 - readable. matched: src/arm9/FUN_0207f178.c
/* Clear all backing words in the BitSet and reset set_count to zero. */
#include <psz_status.h>

void BitSet_ClearAll(BitSet *bitset)
{
    u32 *cur_word = bitset->words;

    if (cur_word) {
        u32 *end_word = cur_word + bitset->word_count;

        for (; cur_word < end_word; cur_word++)
            *cur_word = 0;
    }
    bitset->set_count = 0;
}
