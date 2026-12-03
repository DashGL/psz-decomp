// FUN_020cf644 - readable. matched: src/arm9/FUN_020cf644.c
/* Parse a GameSpy GP ID response, queue the operation's completion callback with the parsed integer, and finish. */
#include "psz_game_v10.h"

int GpOp_HandleIdResponse(void *conn, G10GpOp *op, const char *response)
{
    char val_buf[G10_GP_ID_BUF_SIZE];
    int parsed_id;
    G10GpCallbackPair cb;

    if (G10_GpCheckErrorResponse(conn, response, 1))
        return G10_GP_RESULT_NET_ERROR;
    if (crt_memcmp(response, G10_GpPrefixIdResp, G10_GP_ID_PREFIX_LEN)) {
        G10_GpSetErrorCode(conn, 1, G10_GpErrBadIdResp);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    if (!G10_GpParseKeyValue(response, G10_GpKeyIdValue, val_buf, G10_GP_ID_BUF_SIZE)) {
        G10_GpSetErrorCode(conn, 1, G10_GpErrBadIdResp);
        G10_GpReportError(conn, G10_GP_RESULT_PARAM_ERROR, 1);
        return G10_GP_RESULT_PARAM_ERROR;
    }
    parsed_id = G10_Atoi(val_buf);
    cb.callback_fn = op->cb.callback_fn;
    cb.user_data = op->cb.user_data;
    if (cb.callback_fn) {
        G10GpCallbackPair *arg = G10_GsMalloc(sizeof(G10GpCallbackPair));
        if (!arg) {
            G10_GpSetErrorString(conn, G10_GpErrOutOfMemId);
            return G10_GP_RESULT_MEM_ERROR;
        }
        arg->user_data = parsed_id;
        arg->callback_fn = 0;
        {
            int status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
        }
    }
    G10_GpFinishOperation(conn, op);
    return G10_GP_RESULT_OK;
}
