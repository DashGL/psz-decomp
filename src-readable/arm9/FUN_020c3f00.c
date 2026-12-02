// FUN_020c3f00 - readable. matched: src/arm9/FUN_020c3f00.c
/* Copy up to limit bytes from src to dst, NUL-padding once NUL or control byte 1 is hit. */
#include <psz_core.h>

u32 PSZ_StrCopyPadControl1(s8 *dst, const s8 *src, u32 limit)
{
    u32 copied = 0;
    u32 i;

    if (dst && src) {
        for (i = 0; i < limit; ++i) {
            s8 ch = *src;
            if (ch && ch != 1) {
                *dst = ch;
                ++src;
                ++copied;
            } else
                *dst = 0;
            ++dst;
        }
    }
    return copied;
}
