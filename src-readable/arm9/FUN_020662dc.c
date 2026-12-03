// FUN_020662dc - readable. matched: src/arm9/FUN_020662dc.c
/* Format a va_list string into a size-bounded destination buffer via STD_TVSNPrintf. */
#include <psz_nitro_arm_v2.h>

int OS_VSNPrintf(char *dst, u32 len, const char *fmt, OSVaList vlist)
{
    return STD_TVSNPrintf(dst, len, fmt, vlist);
}
