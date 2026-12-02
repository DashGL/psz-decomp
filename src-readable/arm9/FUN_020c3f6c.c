// FUN_020c3f6c - readable. matched: src/arm9/FUN_020c3f6c.c
/* Return the length of a NUL-terminated signed byte string bounded by limit. */
#include <psz_engine_v3.h>

u32 PSZ_StrNLen(const s8 *text, u32 limit)
{
    u32 char_count = 0;

    if (!text)
        return char_count;
    while (*text && char_count < limit) {
        text++;
        char_count++;
    }
    return char_count;
}
