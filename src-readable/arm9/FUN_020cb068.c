// FUN_020cb068 - readable. matched: src/arm9/FUN_020cb068.c
/* Append a single character to a GPI output buffer, growing capacity in 2048-byte increments. */
#include "psz_upper_v7.h"

s32 Gpi_AppendCharToBuffer(GpiConnection **conn_ptr, GpiBuffer *out_buf, char ch)
{
    char *buf_data;
    s32 buf_cap;
    s32 buf_len;
    if (!out_buf)
        Upper7_AssertFailed(g_GpiOutBufAssertExpr, g_GpiBufferFileName, g_GpiAppendCharFuncName, GPI_ASSERT_APPEND_CHAR_LINE);
    buf_len = out_buf->length;
    buf_cap = out_buf->capacity;
    buf_data = out_buf->data;
    if (buf_cap == buf_len) {
        buf_cap += GP_BUF_GROW_CHUNK;
        buf_data = GsMem_Realloc(buf_data, buf_cap + 1);
        if (!buf_data) {
            Gpi_SetErrorString(conn_ptr, g_GpiBufErrOom);
            return GP_ERR_MEMORY;
        }
    }
    buf_data[buf_len] = ch;
    buf_data[buf_len + 1] = 0;
    out_buf->length++;
    out_buf->capacity = buf_cap;
    out_buf->data = buf_data;
    return GP_ERR_OK;
}
