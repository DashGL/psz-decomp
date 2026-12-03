// FUN_020d1b58 - readable. matched: src/arm9/FUN_020d1b58.c
/* Store a GPI error string (up to 256 bytes) and error code on a connection. */
#include "psz_upper_v3.h"

void Gpi_SetError(GpiConnection **conn_handle, u32 error_code, const char *message)
{
    GpiConnection *conn = *conn_handle;
    Gpi_SetErrorStringLen(conn, message, GPI_ERROR_STRING_MAX_LEN);
    conn->error_code = error_code;
}
