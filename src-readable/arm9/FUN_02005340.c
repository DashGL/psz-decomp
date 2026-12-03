// FUN_02005340 - readable. matched: src/arm9/FUN_02005340.c
/* Convert an ASCII floating-point string to double via strtod (atof). */
#include <psz_sdk_arm_v3.h>

double MSL_AsciiToDouble(const char *str)
{
    return MSL_StrToDouble(str, 0);
}
