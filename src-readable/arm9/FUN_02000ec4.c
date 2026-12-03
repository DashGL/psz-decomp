// FUN_02000ec4 - readable. matched: src/arm9/FUN_02000ec4.c
/* Return the absolute value of a 32-bit signed integer (abs). */
#include <psz_sdk_arm_v3.h>

s32 MSL_Abs(s32 value)
{
    if (value < 0)
        value = MSL_NEG_WRAP_S32(value);
    return value;
}
