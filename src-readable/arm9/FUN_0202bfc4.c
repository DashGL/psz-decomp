// FUN_0202bfc4 - readable. matched: src/arm9/FUN_0202bfc4.c
/* Decode a big-endian byte stream into an array of 32-bit words for SHA-1. */
#include <psz_nns_arm_v2.h>

u32 *CPSi_Sha1DecodeBE32(u32 *out_words, const u8 *in_bytes, u32 byte_len)
{
    u32 off;

    for (off = 0; off < byte_len; off += 4)
        *out_words++ = NNS2_READ_BE32(in_bytes, off);
    return out_words;
}
