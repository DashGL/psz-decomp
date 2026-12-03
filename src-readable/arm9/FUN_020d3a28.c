// FUN_020d3a28 - readable. matched: src/arm9/FUN_020d3a28.c
/* Validate a GT2 server challenge packet, send the client response, and advance to awaiting accept. */
#include "psz_upper_v9.h"

s32 Gti2_HandleServerChallenge(Gti2Connection *conn, const char *msg, s32 msg_len)
{
    char response[GTI2_CHALLENGE_LEN];
    if (conn->state != GTI2_STATE_AWAITING_SRV_CHAL) {
        if (Gti2_HandleUnrecognizedMsg(conn))
            return 1;
        return 0;
    }
    if (msg_len < GTI2_SRV_CHALLENGE_MIN_LEN) {
        if (Gti2_HandleUnrecognizedMsg(conn))
            return 1;
        return 0;
    }
    if (!Gti2_CheckResponse(msg, conn->response_buf)) {
        if (Gti2_HandleUnrecognizedMsg(conn))
            return 1;
        return 0;
    }
    Gti2_GetResponse(response, msg + GTI2_CHALLENGE_LEN);
    if (!Gti2_SendClientResponse(conn, response, conn->initial_msg, conn->initial_msg_len))
        return 0;
    if (conn->initial_msg) {
        Gs_Free(conn->initial_msg);
        conn->initial_msg = 0;
    }
    conn->state = GTI2_STATE_AWAITING_ACCEPT;
    return 1;
}
