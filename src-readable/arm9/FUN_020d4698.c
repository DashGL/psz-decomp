// FUN_020d4698 - readable. matched: src/arm9/FUN_020d4698.c
/* Queue and transmit a reliable GT2 application message. */
#include "psz_upper_v8.h"

s32 Gti2_SendAppReliable(Gti2Connection *conn, const void *payload, s32 payload_len)
{
    s32 overflow;
    if (Gti2_StartReliableMessage(conn, GTI2_MSG_APP_RELIABLE, payload_len + GTI2_REL_HDR_OVERHEAD, &overflow) == 0)
        return 0;
    if (overflow)
        return 1;
    Gti2_BufferWriteData(&conn->outgoing_buffer, payload, payload_len);
    if (Gti2_EndReliableMessage(conn))
        return 1;
    return 0;
}
