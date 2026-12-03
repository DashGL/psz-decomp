// FUN_02008354 - readable. matched: src/arm9/FUN_02008354.c
/* Scale a double-precision floating-point value by 2^exp_delta via frexp and ldexp (scalbn). */
#include <psz_sdk_arm_v3.h>

double MSL_ScaleByPow2(double value, s32 exp_delta)
{
    s32 exponent;
    double mantissa = MSL_FrExp(value, &exponent);

    exponent += exp_delta;
    return MSL_LdExp(mantissa, exponent);
}
