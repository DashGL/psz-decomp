// FUN_020d4b14 - readable. matched: src/arm9/FUN_020d4b14.c
/* Stamp the current expected serial into a queued reliable message and resend it. */
#include "psz_upper_v8.h"

s32 Gti2_ResendMessage(Gti2Connection *conn, Gti2OutgoingMsg *msg)
{
    Gti2_WriteU16Be(conn->outgoing_buffer.buffer, msg->start + conn->socket->magic_header_len + 5, conn->expected_serial);
    if (Gti2_SendDatagram(conn, conn->outgoing_buffer.buffer + msg->start, msg->len) == 0)
        return 0;
    msg->last_send_time = conn->last_send_time;
    if (conn->outgoing_buffer.buffer[msg->start + conn->socket->magic_header_len + 2] == GTI2_MSG_SERVER_CHALLENGE)
        conn->challenge_time = conn->last_send_time;
    return 1;
}
