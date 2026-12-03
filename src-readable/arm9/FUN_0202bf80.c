// FUN_0202bf80 - readable. matched: src/arm9/FUN_0202bf80.c
/* Encode an array of 32-bit words into a big-endian byte stream for SHA-1. */
#include <psz_nns_arm_v2.h>

void CPSi_Sha1EncodeBE32(u8 *out_bytes, const u32 *in_words, u32 byte_len)
{
    u32 idx;

    byte_len >>= 2;
    for (idx = 0; idx < byte_len; idx++) {
        u32 word = *in_words++;
        out_bytes[0] = NNS2_U8(word >> 24);
        out_bytes[1] = NNS2_U8(word >> 16);
        out_bytes[2] = NNS2_U8(word >> 8);
        out_bytes[3] = NNS2_U8(word);
        out_bytes += 4;
    }
}
