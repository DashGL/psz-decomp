// FUN_020d46e4 - readable. matched: src/arm9/FUN_020d46e4.c
/* Queue and transmit a reliable GT2 client-challenge handshake message. */
#include "psz_upper_v8.h"

s32 Gti2_SendClientChallenge(Gti2Connection *conn, const u8 *challenge)
{
    s32 overflow;
    if (Gti2_StartReliableMessage(conn, GTI2_MSG_CLIENT_CHALLENGE, conn->socket->magic_header_len + GTI2_CHALLENGE_OVERHEAD, &overflow) == 0)
        return 0;
    if (overflow)
        return 1;
    Gti2_BufferWriteData(&conn->outgoing_buffer, challenge, GTI2_CHALLENGE_LEN);
    if (Gti2_EndReliableMessage(conn))
        return 1;
    return 0;
}
