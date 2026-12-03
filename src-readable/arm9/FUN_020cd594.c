// FUN_020cd594 - readable. matched: src/arm9/FUN_020cd594.c
/* Append a key string and value string to the second GPI connection key-value buffer. */
#include "psz_upper_v2.h"

s32 Gpi_AppendKeyValPairB(GpiConnection **conn_ptr, const char *key_str, const char *val_str)
{
    GpiConnection *conn = *conn_ptr;
    s32 status = Gpi_AppendString(conn_ptr, &conn->keyval_buf_b, key_str);
    if (!status) {
        status = Gpi_AppendString(conn_ptr, &conn->keyval_buf_b, val_str);
        if (!status)
            return GP_ERR_OK;
    }
    return status;
}
