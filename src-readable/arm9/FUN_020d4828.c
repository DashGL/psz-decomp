// FUN_020d4828 - readable. matched: src/arm9/FUN_020d4828.c
/* Queue and transmit a reliable GT2 connection-reject message with reason bytes. */
#include "psz_upper_v8.h"

s32 Gti2_SendReject(Gti2Connection *conn, const void *reason, s32 reason_len)
{
    s32 overflow;
    if (Gti2_StartReliableMessage(conn, GTI2_MSG_REJECT, reason_len + GTI2_REL_HDR_OVERHEAD + conn->socket->magic_header_len, &overflow) == 0)
        return 0;
    if (overflow)
        return 1;
    Gti2_BufferWriteData(&conn->outgoing_buffer, reason, reason_len);
    if (Gti2_EndReliableMessage(conn))
        return 1;
    return 0;
}
