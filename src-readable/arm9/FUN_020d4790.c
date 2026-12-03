// FUN_020d4790 - readable. matched: src/arm9/FUN_020d4790.c
/* Queue and transmit a reliable GT2 client-response message with initial connect payload. */
#include "psz_upper_v8.h"

s32 Gti2_SendClientResponse(Gti2Connection *conn, const u8 *response, const void *init_data, s32 init_len)
{
    s32 overflow;
    if (Gti2_StartReliableMessage(conn, GTI2_MSG_CLIENT_RESPONSE, init_len + GTI2_CHALLENGE_OVERHEAD + conn->socket->magic_header_len, &overflow) == 0)
        return 0;
    if (overflow)
        return 1;
    Gti2_BufferWriteData(&conn->outgoing_buffer, response, GTI2_CHALLENGE_LEN);
    Gti2_BufferWriteData(&conn->outgoing_buffer, init_data, init_len);
    if (Gti2_EndReliableMessage(conn))
        return 1;
    return 0;
}
