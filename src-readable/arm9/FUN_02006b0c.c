// FUN_02006b0c - readable. matched: src/arm9/FUN_02006b0c.c
/* Decompose a double into a normalized fraction in [0.5, 1.0) and base-2 exponent (frexp). */
#include <psz_sdk_arm_v3.h>

double MSL_FrExp(double value, s32 *exp_out)
{
    s32 hi_word = MSL_DBL_HI_S32(value);
    s32 abs_hi = hi_word & SDK_V3_S32(MSL_DBL_ABS_MASK);
    s32 lo_word = MSL_DBL_LO_S32(value);

    *exp_out = 0;
    if (abs_hi >= SDK_V3_S32(MSL_DBL_EXP_MASK) || (abs_hi | lo_word) == 0)
        return value;
    if (abs_hi < MSL_DBL_SUBNORMAL_LIMIT) {
        value *= MSL_DBL_TWO54;
        hi_word = MSL_DBL_HI_S32(value);
        abs_hi = hi_word & SDK_V3_S32(MSL_DBL_ABS_MASK);
        *exp_out = -54;
    }
    *exp_out += (abs_hi >> 20) - MSL_DBL_EXP_BIAS_HALF;
    MSL_DBL_HI_S32(value) = (hi_word & MSL_DBL_EXP_CLEAR_MASK) | MSL_DBL_EXP_HALF_BITS;
    return value;
}
