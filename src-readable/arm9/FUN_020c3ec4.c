// FUN_020c3ec4 - readable. matched: src/arm9/FUN_020c3ec4.c
/* Append up to limit bytes from src onto dst, stopping at NUL or control byte 1. */
#include <psz_core.h>

s8 *PSZ_StrCatControl1(s8 *dst, const s8 *src, u32 limit)
{
    s8 *original = dst;
    u32 count;

    if (dst && src) {
        while (*dst)
            dst++;
        count = 0;
        while (*src && *src != 1 && count < limit) {
            *dst = *src;
            dst++;
            src++;
            count++;
        }
        *dst = 0;
    }
    return original;
}
