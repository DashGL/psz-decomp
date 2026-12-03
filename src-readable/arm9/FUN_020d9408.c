// FUN_020d9408 - readable. matched: src/arm9/FUN_020d9408.c
/* Write a NUL-terminated string (or empty string if NULL) into a cursor buffer. */
#include "psz_upper_v5.h"

void SbBuffer_WriteString(char **cursor_ptr, const char *str, s32 *written_len)
{
    s32 byte_len;
    if (!str)
        str = g_SbEmptyString;
    byte_len = Upper5_StrLen(str) + 1;
    Upper5_MemCpy(*cursor_ptr, str, byte_len);
    *written_len += byte_len;
    *cursor_ptr += byte_len;
}
