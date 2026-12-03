// FUN_020cb744 - readable. matched: src/arm9/FUN_020cb744.c
/* Compact a GPI buffer by discarding its consumed prefix and NUL-terminating the remainder. */
#include "psz_upper_v2.h"

s32 Gpi_ConsumeBuffer(void *unused_conn, GpiBuffer *buf)
{
    if (!buf || !buf->data || !buf->consumed)
        return GP_ERR_OK;
    buf->length -= buf->consumed;
    if (buf->length)
        Upper2_MemMove(buf->data, buf->data + buf->consumed, buf->length);
    buf->data[buf->length] = 0;
    buf->consumed = 0;
    return GP_ERR_OK;
}
