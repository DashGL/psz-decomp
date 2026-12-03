// FUN_0202bf3c - readable. matched: src/arm9/FUN_0202bf3c.c
/* Compute, rotate left by 1, and store the next SHA-1 message schedule word W[slot]. */
#include <psz_nns_arm_v2.h>

u32 CPSi_Sha1ExpandWord(u32 slot, u32 *schedule)
{
    u32 word = schedule[(slot + 13) & 15] ^ schedule[slot ^ 8] ^ schedule[(slot + 2) & 15] ^ schedule[slot];

    word = NNS2_ROTATE_LEFT_1(word);
    schedule[slot] = word;
    return word;
}
