// FUN_02005898 - readable. matched: src/arm9/FUN_02005898.c
/* Convert a base-10 ASCII integer string to a signed 32-bit integer via strtol (atoi). */
#include <psz_sdk_arm_v3.h>

s32 MSL_AsciiToInt(const char *str)
{
    return MSL_StrToLong(str, 0, 10);
}
