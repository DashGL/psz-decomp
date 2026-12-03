// FUN_02006e8c - readable. matched: src/arm9/FUN_02006e8c.c
/* Increment a base-10 decimal digit array from position count-1 upward, propagating carries. */
#include <psz_sdk_arm_v3.h>

void MSL_DecIncrementDigit(MslDecimal *dec, s32 count)
{
    u8 *first_digit = dec->digits;
    u8 *digit_ptr = first_digit + count - 1;

    for (;;) {
        if (*digit_ptr < 9) {
            *digit_ptr += 1;
            return;
        }
        if (digit_ptr == first_digit) {
            *digit_ptr = 1;
            dec->exp++;
            return;
        }
        *digit_ptr-- = 0;
    }
}
