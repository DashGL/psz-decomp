// FUN_0207f048 - readable. matched: src/arm9/FUN_0207f048.c
/* Zero-initialize a BitSet header and allocate backing storage for capacity bits. */
#include <psz_status.h>

BitSet *BitSet_Ctor(BitSet *bitset, u32 capacity)
{
    bitset->words = 0;
    bitset->bit_cap = 0;
    bitset->word_count = 0;
    bitset->set_count = 0;
    BitSet_Alloc(bitset, capacity);
    return bitset;
}
