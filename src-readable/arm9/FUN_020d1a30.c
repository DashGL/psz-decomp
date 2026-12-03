// FUN_020d1a30 - readable. matched: src/arm9/FUN_020d1a30.c
/* Parse the next backslash-delimited key and value pair from a GP response buffer and advance index. */
#include "psz_upper_v9.h"

s32 Gpi_ReadKeyAndValue(void *conn, const char *buffer, s32 *cursor_index, char *key_out, char *value_out)
{
    s32 ch;
    s32 len;
    const char *origin;

    if (!buffer)
        Upper9_AssertFail(GPI_UTIL_BUF_EXPR_STR, GPI_UTIL_FILE_STR, GPI_UTIL_READKV_FUNC_STR, GPI_ASSERT_READKV_BUF_LINE);
    if (!key_out)
        Upper9_AssertFail(GPI_UTIL_KEY_EXPR_STR, GPI_UTIL_FILE_STR, GPI_UTIL_READKV_FUNC_STR, GPI_ASSERT_READKV_KEY_LINE);
    if (!value_out)
        Upper9_AssertFail(GPI_UTIL_VAL_EXPR_STR, GPI_UTIL_FILE_STR, GPI_UTIL_READKV_FUNC_STR, GPI_ASSERT_READKV_VAL_LINE);
    buffer += *cursor_index;
    origin = buffer;
    if (*buffer++ != GPI_DELIM_BACKSLASH) {
        Gpi_SetError(conn, GPI_ERR_PARSE, GPI_UTIL_PARSE_ERR_STR);
        Gpi_CallErrorCallback(conn, GPI_RESULT_NETWORK_ERR, 1);
        return GPI_RESULT_NETWORK_ERR;
    }
    for (len = 0; (ch = *buffer++) != GPI_DELIM_BACKSLASH; len++) {
        if (!ch) {
            Gpi_SetError(conn, GPI_ERR_PARSE, GPI_UTIL_PARSE_ERR_STR);
            Gpi_CallErrorCallback(conn, GPI_RESULT_NETWORK_ERR, 1);
            return GPI_RESULT_NETWORK_ERR;
        }
        if (len == GPI_KV_MAX_INDEX) {
            Gpi_SetError(conn, GPI_ERR_PARSE, GPI_UTIL_PARSE_ERR_STR);
            Gpi_CallErrorCallback(conn, GPI_RESULT_NETWORK_ERR, 1);
            return GPI_RESULT_NETWORK_ERR;
        }
        *key_out++ = UPPER9_TO_CHAR(ch);
    }
    *key_out = 0;
    for (len = 0; (ch = *buffer++) != GPI_DELIM_BACKSLASH && ch; len++) {
        if (len == GPI_KV_MAX_INDEX) {
            Gpi_SetError(conn, GPI_ERR_PARSE, GPI_UTIL_PARSE_ERR_STR);
            Gpi_CallErrorCallback(conn, GPI_RESULT_NETWORK_ERR, 1);
            return GPI_RESULT_NETWORK_ERR;
        }
        *value_out++ = UPPER9_TO_CHAR(ch);
    }
    *value_out = 0;
    *cursor_index += (buffer - origin) - 1;
    return 0;
}
