// FUN_020d2b30 - readable. matched: src/arm9/FUN_020d2b30.c
/* Append bytes (or a NUL-terminated string when len is -1) into a GT2 byte buffer. */
#include "psz_upper_v8.h"

void Gti2_BufferWriteData(Gti2Buffer *buf, const void *data, s32 len)
{
    if (data && len) {
        if (len == -1)
            len = Upper8_StrLen(data);
        if (buf->len + len > buf->size)
            Upper8_AssertFail(g_Gti2AssertBufFitExpr, g_Gti2AssertBufferFile, g_Gti2AssertWriteDataFunc, GTI2_BUF_ASSERT_WRITE_LINE);
        Upper8_MemCpy(buf->buffer + buf->len, data, len);
        buf->len += len;
    }
}
