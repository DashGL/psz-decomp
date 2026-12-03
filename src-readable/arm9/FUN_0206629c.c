// FUN_0206629c - readable. matched: src/arm9/FUN_0206629c.c
/* Format a va_list string into an unbounded destination buffer via OS_VSNPrintf. */
#include <psz_nitro_arm_v2.h>

int OS_VSPrintf(char *dst, const char *fmt, OSVaList vlist)
{
    return OS_VSNPrintf(dst, OS_SPRINTF_MAX_LEN, fmt, vlist);
}
