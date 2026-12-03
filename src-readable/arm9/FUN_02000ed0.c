// FUN_02000ed0 - readable. matched: src/arm9/FUN_02000ed0.c
/* Return the absolute value of a 32-bit signed integer (labs). */
#include <psz_sdk_arm_v3.h>

s32 MSL_LAbs(s32 value)
{
    return value < 0 ? MSL_NEG_WRAP_S32(value) : value;
}
