// FUN_020cb1a0 - readable. matched: src/arm9/FUN_020cb1a0.c
/* Format a signed decimal integer and append it to a GPI output buffer. */
#include "psz_upper_v2.h"

s32 Gpi_AppendInt(void *conn_ptr, void *buffer, s32 value)
{
    char decimal_buf[16];
    Upper2_SPrintf(decimal_buf, g_GpiFmtDecimalInt, value);
    return Gpi_AppendString(conn_ptr, buffer, decimal_buf);
}
