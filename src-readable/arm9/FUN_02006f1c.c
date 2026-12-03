// FUN_02006f1c - readable. matched: src/arm9/FUN_02006f1c.c
/* Convert a 64-bit unsigned integer into normalized base-10 digits in an MSL decimal struct. */
#include <psz_sdk_arm_v3.h>

void MSL_UInt64ToDec(MslDecimal *dec, u64 value)
{
    u8 *left;
    u8 *right;

    dec->sign = 0;
    dec->length = 0;
    if (value) {
        do {
            dec->digits[dec->length++] = SDK_V3_U8(value % 10ULL);
            value /= 10ULL;
        } while (value);
    }
    left = dec->digits;
    right = left + dec->length - 1;
    while (left < right) {
        u8 hi_digit = *right;
        u8 lo_digit = *left;
        *left++ = hi_digit;
        *right-- = lo_digit;
    }
    dec->exp = SDK_V3_S16(dec->length - 1);
}
