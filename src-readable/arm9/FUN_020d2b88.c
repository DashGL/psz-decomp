// FUN_020d2b88 - readable. matched: src/arm9/FUN_020d2b88.c
/* Remove a slice of bytes from a GT2 byte buffer, shifting trailing data down. */
#include "psz_upper_v8.h"

void Gti2_BufferShorten(Gti2Buffer *buf, s32 start, s32 shorten_by)
{
    if (start == -1)
        start = buf->len - shorten_by;
    if (start > buf->len)
        Upper8_AssertFail(g_Gti2AssertStartExpr, g_Gti2AssertBufferFile, g_Gti2AssertShortenFunc, GTI2_BUF_ASSERT_START_LINE);
    if (shorten_by > buf->len - start)
        Upper8_AssertFail(g_Gti2AssertShortenExpr, g_Gti2AssertBufferFile, g_Gti2AssertShortenFunc, GTI2_BUF_ASSERT_SHORTEN_LINE);
    Upper8_MemMove(buf->buffer + start, buf->buffer + start + shorten_by, buf->len - start - shorten_by);
    buf->len -= shorten_by;
}
