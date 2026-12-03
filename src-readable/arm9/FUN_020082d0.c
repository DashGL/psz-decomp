// FUN_020082d0 - readable. matched: src/arm9/FUN_020082d0.c
/* Extract the IEEE-754 sign bit mask of a double-precision floating-point value. */
#include <psz_sdk_arm_v3.h>

u32 MSL_DoubleSignBit(double value, ...)
{
    u32 *words = SDK_V3_U32_PTR(&value);
    return words[1] & MSL_DBL_SIGN_MASK;
}
