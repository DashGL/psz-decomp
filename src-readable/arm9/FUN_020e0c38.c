// FUN_020e0c38 - readable. matched: src/arm9/FUN_020e0c38.c
/* Return the length in 16-bit code units of a NUL-terminated wide string. */
#include "psz_upper_v4.h"

u32 DwcCommon_WcsLen(const u16 *wide_str)
{
    u32 count = 0;
    while (*wide_str) {
        wide_str++;
        count++;
    }
    return count;
}
