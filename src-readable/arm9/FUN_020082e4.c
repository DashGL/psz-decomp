// FUN_020082e4 - readable. matched: src/arm9/FUN_020082e4.c
/* Classify an IEEE-754 double into NaN, infinite, zero, subnormal, or normal (fpclassify). */
#include <psz_sdk_arm_v3.h>

s32 MSL_DoubleClassify(double value, ...)
{
    switch (MSL_DBL_HI_U32(value) & MSL_DBL_EXP_MASK) {
    case MSL_DBL_EXP_MASK:
        if ((MSL_DBL_HI_U32(value) & MSL_DBL_FRAC_HI_MASK) || MSL_DBL_LO_U32(value))
            return MSL_FP_NAN;
        else
            return MSL_FP_INFINITE;
    case 0:
        if ((MSL_DBL_HI_U32(value) & MSL_DBL_FRAC_HI_MASK) || MSL_DBL_LO_U32(value))
            return MSL_FP_SUBNORMAL;
        else
            return MSL_FP_ZERO;
    }
    return MSL_FP_NORMAL;
}
