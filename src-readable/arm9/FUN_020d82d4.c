// FUN_020d82d4 - readable. matched: src/arm9/FUN_020d82d4.c
/* Split a mutable string on a single-character delimiter using a static scan cursor. */
#include "psz_upper_v5.h"

s8 *SbStrTok_Next(s8 *input_str, s32 delimiter)
{
    s8 *token_start, *cursor;
    s32 ch;
    if (input_str)
        g_SbStrTokCursor = input_str;
    token_start = g_SbStrTokCursor;
    cursor = token_start;
    while ((ch = *cursor) && ch != delimiter) {
        cursor++;
        g_SbStrTokCursor = cursor;
    }
    if (cursor == token_start)
        token_start = 0;
    if (ch) {
        g_SbStrTokCursor++;
        *cursor = 0;
    }
    return token_start;
}
