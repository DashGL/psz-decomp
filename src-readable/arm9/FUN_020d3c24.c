// FUN_020d3c24 - readable. matched: src/arm9/FUN_020d3c24.c
/* Increment the expected receive sequence number and dispatch an in-order reliable GT2 message by type. */
#include "psz_upper_v9.h"

s32 Gti2_HandleReliableMessage(Gti2Connection *conn, s32 msg_type, const void *msg, s32 msg_len)
{
    conn->expected_recv_seq++;
    if (msg_type == GTI2_MSG_APP_RELIABLE) {
        if (!Gti2_HandleAppMessage(conn, msg, msg_len))
            return 0;
    } else if (msg_type == GTI2_MSG_CLIENT_CHALLENGE) {
        if (!Gti2_HandleClientChallenge(conn, msg, msg_len))
            return 0;
    } else if (msg_type == GTI2_MSG_SERVER_CHALLENGE) {
        if (!Gti2_HandleServerChallenge(conn, msg, msg_len))
            return 0;
    } else if (msg_type == GTI2_MSG_CLIENT_RESPONSE) {
        if (!Gti2_HandleClientResponse(conn, msg, msg_len))
            return 0;
    } else if (msg_type == GTI2_MSG_ACCEPT) {
        if (!Gti2_HandleAccept(conn))
            return 0;
    } else if (msg_type == GTI2_MSG_REJECT) {
        if (!Gti2_HandleReject(conn, msg, msg_len))
            return 0;
    } else if (msg_type == GTI2_MSG_CLOSE) {
        if (!Gti2_HandleClose(conn))
            return 0;
    }
    return 1;
}
