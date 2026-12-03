// FUN_02006bc8 - readable. matched: src/arm9/FUN_02006bc8.c
/* Scale an IEEE-754 double by 2^scale_exp with subnormal normalization and overflow/underflow handling. */
#include "psz_sdk_arm_v4.h"

double MSL_Scalbn(double val, s32 scale_exp)
{
    s32 exp_bits, hi_word, lo_word;

    if (MSL_V4_FpClassifyDouble(val) <= MSL_V4_FP_INF_OR_NAN_MAX || 0.0 == val)
        return val;
    hi_word = MSL_V4_DBL_HI(val);
    lo_word = MSL_V4_DBL_LO(val);
    exp_bits = (hi_word & MSL_V4_DBL_EXP_MASK) >> MSL_V4_DBL_EXP_SHIFT;
    if (!exp_bits) {
        if ((lo_word | (hi_word & MSL_V4_DBL_ABS_MASK)) == 0)
            return val;
        val *= MSL_V4_DBL_TWO54;
        hi_word = MSL_V4_DBL_HI(val);
        exp_bits = ((hi_word & MSL_V4_DBL_EXP_MASK) >> MSL_V4_DBL_EXP_SHIFT) - MSL_V4_SUBNORM_SHIFT;
        if (scale_exp < -MSL_V4_SCALBN_EXP_LIMIT)
            return MSL_V4_DBL_TINY * val;
    }
    if (exp_bits == MSL_V4_DBL_EXP_INF)
        return val + val;
    exp_bits += scale_exp;
    if (exp_bits > MSL_V4_DBL_EXP_MAX_NORM)
        return MSL_V4_DBL_HUGE * MSL_V4_CopySign(MSL_V4_DBL_HUGE, val);
    if (exp_bits > 0) {
        MSL_V4_DBL_HI(val) = (hi_word & MSL_V4_DBL_EXP_CLEAR_MASK) | (exp_bits << MSL_V4_DBL_EXP_SHIFT);
        return val;
    }
    if (exp_bits <= -MSL_V4_SUBNORM_SHIFT) {
        if (scale_exp > MSL_V4_SCALBN_EXP_LIMIT)
            return MSL_V4_DBL_HUGE * MSL_V4_CopySign(MSL_V4_DBL_HUGE, val);
        return MSL_V4_DBL_TINY * MSL_V4_CopySign(MSL_V4_DBL_TINY, val);
    }
    exp_bits += MSL_V4_SUBNORM_SHIFT;
    MSL_V4_DBL_HI(val) = (hi_word & MSL_V4_DBL_EXP_CLEAR_MASK) | (exp_bits << MSL_V4_DBL_EXP_SHIFT);
    return MSL_V4_DBL_TWOM54 * val;
}
