// FUN_02006aec - readable. matched: src/arm9/FUN_02006aec.c
/* Clear the IEEE-754 sign bit of a double-precision floating-point value (fabs). */
#include <psz_sdk_arm_v3.h>

double MSL_FAbs(double value)
{
    MSL_DBL_HI_U32(value) &= MSL_DBL_ABS_MASK;
    return value;
}
