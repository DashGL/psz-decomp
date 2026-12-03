// FUN_0200758c - readable. matched: src/arm9/FUN_0200758c.c
/* Test whether two MSL decimal numbers represent the same mathematical value, ignoring trailing zeros. */
#include <psz_sdk_arm_v3.h>

s32 MSL_DecEquals(MslDecimal *lhs, MslDecimal *rhs)
{
    s32 rhs_len, idx, common_len, lhs_len;

    if (!lhs->digits[0])
        return rhs->digits[0] == 0;
    if (!rhs->digits[0])
        return lhs->digits[0] == 0;
    if (lhs->exp == rhs->exp) {
        lhs_len = lhs->length;
        rhs_len = rhs->length;
        idx = 0;
        common_len = lhs_len;
        if (lhs_len > rhs_len)
            common_len = rhs_len;
        for (; idx < common_len; idx++) {
            if (lhs->digits[idx] != rhs->digits[idx])
                return 0;
        }
        if (common_len == lhs_len)
            lhs = rhs;
        for (; idx < SDK_V3_VOL_U8(lhs->length); idx++) {
            if (lhs->digits[idx])
                return 0;
        }
        return 1;
    }
    return 0;
}
