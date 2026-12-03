// FUN_020d9958 - readable. matched: src/arm9/FUN_020d9958.c
/* Verify that a buffer contains complete NUL-terminated key/value string pairs ending with an empty key. */
#include "psz_upper_v8.h"

s32 Sb_ValidateNullTermPairs(const s8 *cursor, s32 remaining)
{
    while (remaining > 0 && cursor[0]) {
        s32 step = Sb_StrLenInBounds(cursor, remaining);
        if (step < 0)
            return 0;
        remaining -= step;
        cursor += step;
        step = Sb_StrLenInBounds(cursor, remaining);
        if (step < 0)
            return 0;
        cursor += step;
        remaining -= step;
    }
    if (!remaining)
        return 0;
    if (cursor[0])
        return 0;
    return 1;
}
