// FUN_020d170c - readable. matched: src/arm9/FUN_020d170c.c
/* Process a GP revoke-notification reply (\rn\), enqueue its callback, and retire the operation. */
#include "psz_upper_v9.h"

s32 Gpi_ProcessRevokeNotification(GpiConnection **conn, GpiOperation *op, const char *input)
{
    GpiCallbackPair cb;
    if (Gpi_CheckForError(conn, input, 1))
        return GPI_RESULT_SERVER_ERR;
    if (Upper9_StrNCmp(input, g_GpiRnTagStr, GPI_REPLY_TAG_LEN)) {
        Gpi_SetError(conn, GPI_ERR_PARSE, g_GpiUnexpectedDataErrStr);
        Gpi_CallErrorCallback(conn, GPI_RESULT_NETWORK_ERR, 1);
        return GPI_RESULT_NETWORK_ERR;
    }
    cb.func = op->callback.func;
    cb.user_data = op->callback.user_data;
    if (cb.func) {
        s32 *arg = Gs_Malloc(GPI_CB_ARG_SIZE);
        s32 status;
        if (!arg) {
            Gpi_SetErrorString(conn, g_GpiOutOfMemErrStr);
            return GPI_RESULT_MEM_ERR;
        }
        *arg = 0;
        status = Gpi_AddCallback(conn, cb, arg, op, 0);
        if (status)
            return status;
    }
    Gpi_RemoveOperation(conn, op);
    return 0;
}
