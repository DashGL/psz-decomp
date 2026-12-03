// FUN_020d1b74 - readable. matched: src/arm9/FUN_020d1b74.c
/* Copy an error message into a GPI connection with the default 256-byte limit. */
#include "psz_upper_v1.h"

void Gpi_SetErrorString(void **conn_handle, const char *message)
{
    Gpi_SetErrorStringLen(*conn_handle, message, GPI_ERROR_STRING_MAX_LEN);
}
