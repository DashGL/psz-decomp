// FUN_020cb314 - readable. matched: src/arm9/FUN_020cb314.c
/* Append a NUL-terminated string with protocol escaping to a GPI output buffer. */
#include "psz_upper_v2.h"

s32 Gpi_AppendEscapedString(void *conn_ptr, void *buffer, const char *text)
{
    u32 text_len = Upper2_StrLen(text);
    return Gpi_AppendBufferEscaped(conn_ptr, buffer, text, text_len);
}
