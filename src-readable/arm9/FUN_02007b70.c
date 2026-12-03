// FUN_02007b70 - readable. matched: src/arm9/FUN_02007b70.c
/* Convert a double to rounded, zero-padded ASCII decimal digits with adjusted exponent. */
#include "psz_sdk_arm_v4.h"

void MSL_DoubleToDecimalStr(MslV4Decimal *fmt_spec, s32 dbl_lo, s32 dbl_hi, MslV4Decimal *out_dec)
{
    s32 precision = fmt_spec->exp;
    s32 digit_idx;

    MSL_V4_DoubleToDecimal(out_dec, dbl_lo, dbl_hi);
    if (out_dec->digits[0] > 9)
        return;
    if (precision > MSL_V4_DEC_MAX_DIGITS)
        precision = MSL_V4_DEC_MAX_DIGITS;
    MSL_V4_DecimalRoundDigits(out_dec, precision);
    while (out_dec->length < precision)
        out_dec->digits[out_dec->length++] = 0;
    out_dec->exp -= out_dec->length - 1;
    for (digit_idx = 0; digit_idx < out_dec->length; digit_idx++)
        out_dec->digits[digit_idx] += MSL_V4_ASCII_ZERO;
}
