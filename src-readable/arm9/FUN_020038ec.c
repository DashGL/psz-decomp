// FUN_020038ec - readable. matched: src/arm9/FUN_020038ec.c
/* Variadic snprintf wrapper forwarding formatted output to vsnprintf. */
#include <psz_sdk_arm_v3.h>

int crt_snprintf(char *dst, u32 size, const char *fmt, ...)
{
    return SDK_V3_S32(MSL_VSnPrintf(dst, size, fmt, MSL_VA_START(fmt)));
}
