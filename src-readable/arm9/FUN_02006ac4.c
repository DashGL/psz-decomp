// FUN_02006ac4 - readable. matched: src/arm9/FUN_02006ac4.c
/* Copy the IEEE-754 sign bit from sign onto the magnitude of value (copysign). */
#include <psz_sdk_arm_v3.h>

double MSL_CopySign(double value, double sign)
{
    MSL_DBL_HI_U32(value) = (MSL_DBL_HI_U32(value) & MSL_DBL_ABS_MASK)
                          | (MSL_DBL_HI_U32(sign) & MSL_DBL_SIGN_MASK);
    return value;
}
