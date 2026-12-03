// FUN_020cb0cc - readable. matched: src/arm9/FUN_020cb0cc.c
/* Append a length-delimited byte string to a GPI output buffer, reallocating if needed. */
#include "psz_upper_v7.h"

s32 Gpi_AppendStringToBufferLen(void *conn_ptr, GpiBuffer *out_buf, const void *text, s32 text_len)
{
    s32 cur_len;
    s32 cur_cap;
    char *cur_data;
    if (!text)
        Upper7_AssertFailed(g_GpiStrNotNullExpr, g_GpiBufferFileName, g_GpiAppendStrLenFuncName, GPI_ASSERT_APPEND_STR_LINE0);
    if (text_len < 0)
        Upper7_AssertFailed(g_GpiStrLenNonNegExpr, g_GpiBufferFileName, g_GpiAppendStrLenFuncName, GPI_ASSERT_APPEND_STR_LINE1);
    if (!out_buf)
        Upper7_AssertFailed(g_GpiOutBufAssertExpr, g_GpiBufferFileName, g_GpiAppendStrLenFuncName, GPI_ASSERT_APPEND_STR_LINE2);
    if (!text)
        return GP_ERR_OK;
    cur_len = out_buf->length;
    cur_cap = out_buf->capacity;
    cur_data = out_buf->data;
    if (cur_cap - cur_len < text_len) {
        s32 grow_bytes = GP_BUF_GROW_CHUNK;
        if (text_len >= grow_bytes)
            grow_bytes = text_len;
        cur_cap += grow_bytes;
        cur_data = GsMem_Realloc(cur_data, cur_cap + 1);
        if (!cur_data) {
            Gpi_SetErrorString(conn_ptr, g_GpiBufErrOom);
            return GP_ERR_MEMORY;
        }
    }
    Upper7_MemCpy(cur_data + cur_len, text, text_len);
    cur_data[cur_len + text_len] = 0;
    out_buf->length += text_len;
    out_buf->capacity = cur_cap;
    out_buf->data = cur_data;
    return GP_ERR_OK;
}
