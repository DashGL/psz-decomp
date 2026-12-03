// FUN_020dd4e4 - readable. matched: src/arm9/FUN_020dd4e4.c
/* Encode a 64-bit integer of bit_count bits into a NUL-terminated lowercase base-32 string. */
#include "psz_upper_v5.h"

void DwcAcc_EncodeBase32(u64 value, s32 bit_count, char *output)
{
    s32 char_idx;
    s32 digit_count;
    const char *alphabet;
    digit_count = (bit_count + 4) / DWC_ACC_BASE32_BITS_PER_CHAR;
    alphabet = g_DwcAccBase32Alphabet;
    for (char_idx = 0; char_idx < digit_count; char_idx++) {
        *((output + digit_count - 1) - char_idx) = alphabet[value & DWC_ACC_BASE32_MASK];
        value >>= DWC_ACC_BASE32_BITS_PER_CHAR;
    }
    output[digit_count] = 0;
}
