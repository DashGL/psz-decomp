// FUN_020079f0 - readable. matched: src/arm9/FUN_020079f0.c
/* Convert an IEEE-754 double to an exact MslDecimal representation (handling 0, Inf, NaN, and binary scaling). */
#include "psz_sdk_arm_v4.h"

void MSL_DoubleToDecimal(void *out_ptr, double val)
{
    MslV4DecimalFull *out_dec = out_ptr;
    s32 bin_exp;
    MslV4DecimalFull mant_dec;
    MslV4DecimalFull pow2_dec;
    s8 is_neg = MSL_V4_SignbitD(val) != 0;

    if (val == 0.0) {
        out_dec->sign = is_neg;
        out_dec->exp = 0;
        out_dec->length = 1;
        out_dec->first_digit = 0;
        return;
    }
    if (MSL_V4_FpClassifyD(val) <= MSL_V4_FP_INF_OR_NAN_MAX) {
        out_dec->sign = is_neg;
        out_dec->exp = 0;
        out_dec->length = 1;
        out_dec->first_digit = (MSL_V4_FpClassifyD(val) == 1) ? 'N' : 'I';
        return;
    }
    if (is_neg)
        val = 0.0 - val;
    {
        double frac = MSL_V4_Frexp(val, &bin_exp);
        double frac_copy = frac;
        u64 sig_bits = MSL_V4_DBL_AS_U64(frac_copy) | MSL_V4_DBL_IMPLICIT_ONE;
        s32 shift_cnt = MSL_V4_DBL_MANTISSA_BITS - MSL_V4_CountBits64((sig_bits & -sig_bits) - 1);

        MSL_V4_DecimalPow2(&pow2_dec, bin_exp - shift_cnt);
        MSL_V4_Int64ToDecimal(&mant_dec, MSL_V4_DoubleToInt64(MSL_Scalbn(frac, shift_cnt)));
        MSL_V4_DecimalMul(out_dec, &mant_dec, &pow2_dec);
        out_dec->sign = is_neg;
    }
}
