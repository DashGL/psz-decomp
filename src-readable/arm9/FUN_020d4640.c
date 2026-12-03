// FUN_020d4640 - readable. matched: src/arm9/FUN_020d4640.c
/* Transmit the most recently queued reliable GT2 message and clear the pending-ack flag. */
#include "psz_upper_v8.h"

s32 Gti2_EndReliableMessage(Gti2Connection *conn)
{
    s32 count = Gs_ArrayLength(conn->outgoing_messages);
    Gti2OutgoingMsg *last_msg;
    if (count <= 0)
        Upper8_AssertFail(g_Gti2AssertLenPosExpr, g_Gti2AssertMessageFile, g_Gti2AssertEndRelFunc, GTI2_MSG_ASSERT_END_LINE);
    last_msg = Gs_ArrayNth(conn->outgoing_messages, count - 1);
    if (Gti2_SendDatagram(conn, conn->outgoing_buffer.buffer + last_msg->start, last_msg->len) == 0)
        return 0;
    conn->pending_ack = 0;
    return 1;
}
