// FUN_020662b4 - readable. matched: src/arm9/FUN_020662b4.c
/* Format a variadic string into a size-bounded destination buffer. */
#include <psz_nitro_arm_v2.h>

int OS_SNPrintf(char *dst, u32 len, const char *fmt, ...)
{
    return OS_VSNPrintf(dst, len, fmt, OS_VA_START(fmt));
}
