// FUN_0200ad28 - readable. matched: src/arm9/FUN_0200ad28.c
/* Read up to *count_ptr characters from console input into buf, stopping at CR or LF. */
#include <psz_sdk_arm_v3.h>

s32 MSL_ConsoleReadLine(u32 handle, char *buf, u32 *count_ptr)
{
    u32 idx;
    u32 limit;
    s32 ch;

    limit = *count_ptr;
    idx = 0;
    while (idx < limit) {
        ch = MSL_ConsoleGetChar();
        buf[idx] = ch;
        if ((ch & 0xff) == MSL_CHAR_CR || (ch & 0xff) == MSL_CHAR_LF) {
            *count_ptr = idx + 1;
            break;
        }
        idx++;
    }
    return 0;
}
