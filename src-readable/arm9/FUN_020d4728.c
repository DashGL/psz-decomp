// FUN_020d4728 - readable. matched: src/arm9/FUN_020d4728.c
/* Queue and transmit a reliable GT2 server-challenge message containing response and challenge. */
#include "psz_upper_v8.h"

s32 Gti2_SendServerChallenge(Gti2Connection *conn, const u8 *response, const u8 *challenge)
{
    s32 overflow;
    if (Gti2_StartReliableMessage(conn, GTI2_MSG_SERVER_CHALLENGE, conn->socket->magic_header_len + GTI2_SRV_CHAL_OVERHEAD, &overflow) == 0)
        return 0;
    if (overflow)
        return 1;
    Gti2_BufferWriteData(&conn->outgoing_buffer, response, GTI2_CHALLENGE_LEN);
    Gti2_BufferWriteData(&conn->outgoing_buffer, challenge, GTI2_CHALLENGE_LEN);
    if (Gti2_EndReliableMessage(conn) == 0)
        return 0;
    conn->challenge_time = conn->last_send_time;
    return 1;
}
