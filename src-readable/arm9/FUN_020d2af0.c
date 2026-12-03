// FUN_020d2af0 - readable. matched: src/arm9/FUN_020d2af0.c
/* Append a 16-bit unsigned value in big-endian byte order to a GT2 buffer. */
#include "psz_upper_v5.h"

void Gti2_BufferWriteUShort(Gti2Buffer *buf, s32 value)
{
    if (buf->len + 2 > buf->size)
        Upper5_AssertFail(g_Gti2AssertBufExpr, g_Gti2AssertBufFile, g_Gti2AssertWriteUShortFunc, GTI2_WRITE_USHORT_ASSERT_LINE);
    buf->buffer[buf->len++] = value >> 8;
    buf->buffer[buf->len++] = value;
}
