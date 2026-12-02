// FUN_0207f060 - readable. matched: src/arm9/FUN_0207f060.c
/* Release the backing word buffer of a BitSet if allocated. */
#include <psz_status.h>

BitSet *BitSet_Dtor(BitSet *bitset)
{
    if (bitset->words) {
        psz_delete_buf(bitset->words);
        bitset->words = 0;
    }
    return bitset;
}
