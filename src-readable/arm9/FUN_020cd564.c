// FUN_020cd564 - readable. matched: src/arm9/FUN_020cd564.c
/* Append a key string and value string to the first GPI connection key-value buffer. */
#include "psz_upper_v2.h"

s32 Gpi_AppendKeyValPairA(GpiConnection **conn_ptr, const char *key_str, const char *val_str)
{
    GpiConnection *conn = *conn_ptr;
    s32 status = Gpi_AppendString(conn_ptr, &conn->keyval_buf_a, key_str);
    if (!status) {
        status = Gpi_AppendString(conn_ptr, &conn->keyval_buf_a, val_str);
        if (!status)
            return GP_ERR_OK;
    }
    return status;
}
