// FUN_020d1888 - readable. matched: src/arm9/FUN_020d1888.c
/* Check whether a GP server response starts with \error\, populate error fields, and optionally notify. */
#include "psz_upper_v9.h"

s32 Gpi_CheckForError(GpiConnection **conn_ptr, const char *input, s32 notify_cb)
{
    char code_buf[GPI_ERR_CODE_BUF_SIZE];
    GpiConnection *conn = *conn_ptr;
    if (!Upper9_StrNCmp(input, g_GpiErrorTagStr, GPI_ERROR_TAG_LEN)) {
        if (Gpi_ValueForKey(input, g_GpiErrKeyStr, code_buf, GPI_ERR_CODE_BUF_SIZE))
            conn->error_code = Upper9_Atoi(code_buf);
        if (!Gpi_ValueForKey(input, g_GpiErrMsgKeyStr, conn->error_string, GPI_ERR_MSG_BUF_SIZE))
            conn->error_string[0] = 0;
        if (notify_cb)
            Gpi_CallErrorCallback(conn_ptr, GPI_RESULT_SERVER_ERR, UPPER9_DOUBLE_BOOL(Upper9_StrStr(input, g_GpiFatalKeyStr)));
        return 1;
    }
    return 0;
}
