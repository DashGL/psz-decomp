// FUN_0200766c - readable. matched: src/arm9/FUN_0200766c.c
/* Compare two MslDecimal magnitudes, returning 1 if lhs < rhs and 0 otherwise. */
#include "psz_sdk_arm_v4.h"

s32 MSL_DecimalLessThan(MslV4Decimal *lhs, MslV4Decimal *rhs)
{
    s32 idx, min_len, rhs_len, lhs_len;

    if (!lhs->digits[0])
        return rhs->digits[0] != 0;
    if (!rhs->digits[0])
        return 0;
    if (lhs->exp == rhs->exp) {
        lhs_len = lhs->length;
        rhs_len = rhs->length;
        idx = 0;
        min_len = lhs_len;
        if (lhs_len > rhs_len)
            min_len = rhs_len;
        for (; idx < min_len; idx++) {
            u8 rhs_digit = rhs->digits[idx];
            u8 lhs_digit = lhs->digits[idx];
            if (lhs_digit < rhs_digit)
                return 1;
            if (rhs_digit < lhs_digit)
                return 0;
        }
        if (min_len == lhs_len && idx < rhs_len) {
            do {
                if (rhs->digits[idx])
                    return 1;
                idx++;
            } while (idx < SDK_V4_VOL_U8(rhs->length));
        }
        return 0;
    }
    return lhs->exp < rhs->exp;
}
