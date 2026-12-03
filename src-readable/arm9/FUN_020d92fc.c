// FUN_020d92fc - readable. matched: src/arm9/FUN_020d92fc.c
/* Compute a case-insensitive multiplicative string hash modulo bucket_count. */
#include "psz_upper_v5.h"

u32 SbString_HashCaseInsensitive(const char *str, u32 bucket_count)
{
    u32 hash = 0;
    for (; *str; str++) {
        s32 ch = *str;
        if (ch >= 0 && ch < SB_HASH_ASCII_LIMIT)
            ch = g_SbLowerAsciiTable[ch];
        u32 scaled = hash * SB_HASH_MULTIPLIER;
        hash = scaled + ch;
    }
    return hash % bucket_count;
}
