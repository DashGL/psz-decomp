// FUN_020d2abc - readable. matched: src/arm9/FUN_020d2abc.c
/* Append a single byte to a GT2 transfer buffer after asserting remaining capacity. */
#include "psz_upper_v3.h"

void Gti2_BufferWriteByte(Gti2Buffer *buf, char byte_val)
{
    if (buf->len >= buf->size)
        Upper_AssertFail(g_Gti2BufAssertExpr, g_Gti2BufAssertFile, g_Gti2BufAssertFunc, GTI2_BUF_ASSERT_LINE);
    buf->data[buf->len++] = byte_val;
}
