// FUN_020d47e8 - readable. matched: src/arm9/FUN_020d47e8.c
/* Send a GT2 accept control packet and flush an empty ack if not immediately sent. */
#include "psz_upper_v5.h"

s32 Gti2_SendAcceptPacket(Gti2Connection *conn)
{
    s32 was_sent;
    if (!Gti2_SendControlPacket(conn, GTI2_PKT_TYPE_ACCEPT, conn->socket->magic_header_len + GTI2_PKT_HEADER_OVERHEAD, &was_sent))
        return 0;
    if (was_sent)
        return 1;
    if (Gti2_SendEmptyAck(conn))
        return 1;
    return 0;
}
