// FUN_02066274 - readable. matched: src/arm9/FUN_02066274.c
/* Format a variadic string into an unbounded destination buffer. */
#include <psz_nitro_arm_v2.h>

int OS_SPrintf(char *dst, const char *fmt, ...)
{
    return OS_VSPrintf(dst, fmt, OS_VA_START(fmt));
}
