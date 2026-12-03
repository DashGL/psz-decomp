// FUN_020cb184 - readable. matched: src/arm9/FUN_020cb184.c
/* Append a NUL-terminated string directly to a GPI output buffer. */
#include "psz_upper_v2.h"

s32 Gpi_AppendString(void *conn_ptr, void *buffer, const char *text)
{
    u32 text_len = Upper2_StrLen(text);
    return Gpi_AppendBufferRaw(conn_ptr, buffer, text, text_len);
}
