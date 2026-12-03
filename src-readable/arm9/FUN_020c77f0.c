// FUN_020c77f0 - readable. matched: src/arm9/FUN_020c77f0.c
/* Convert ASCII characters in a NUL-terminated string to lowercase in place via lookup table. */
#include "psz_upper_v2.h"

s8 *GsStr_ToLower(s8 *text)
{
    s8 *head = text;
    s32 ch = *text;
    while (ch) {
        if (ch >= 0 && ch < GS_ASCII_LIMIT)
            ch = g_GsAsciiLowerTable[ch];
        *text++ = UPPER2_TO_S8(ch);
        ch = *text;
    }
    return head;
}
