// FUN_020d3abc - readable. matched: src/arm9/FUN_020d3abc.c
/* Validate a GT2 client response packet, auto-accept if no callback exists, or notify connect attempt. */
#include "psz_upper_v9.h"

s32 Gti2_HandleClientResponse(Gti2Connection *conn, const char *msg, s32 msg_len)
{
    if (conn->state != GTI2_STATE_AWAITING_CLI_RESP)
        return UPPER9_BOOL_SELECT(Gti2_HandleUnrecognizedMsg(conn));
    if (msg_len < GTI2_CHALLENGE_LEN)
        return UPPER9_BOOL_SELECT(Gti2_HandleUnrecognizedMsg(conn));
    if (!Gti2_CheckResponse(msg, conn->response_buf))
        return UPPER9_BOOL_SELECT(Gti2_HandleUnrecognizedMsg(conn));
    if (!conn->socket->connect_attempt_cb) {
        if (!Gti2_SendAccept(conn))
            return 0;
        Gti2_ConnectionConnected(conn);
        return 1;
    }
    conn->state = GTI2_STATE_AWAITING_REPLY;
    if (Gti2_ConnectAttemptCallback(conn->socket, conn, conn->ip, conn->port, Gs_CurrentTime() - conn->challenge_time, msg + GTI2_CHALLENGE_LEN, msg_len - GTI2_CHALLENGE_LEN))
        return 1;
    return 0;
}
