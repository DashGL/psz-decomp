// FUN_020d4538 - readable. matched: src/arm9/FUN_020d4538.c
/* Record a queued outgoing reliable GT2 message in the connection's tracking array. */
#include "psz_upper_v8.h"

s32 Gti2_AddOutgoingMessage(Gti2Connection *conn, u16 serial_num, s32 msg_len)
{
    Gti2OutgoingMsg msg = {0};
    s32 prev_count;
    msg.start = conn->outgoing_buffer.len;
    msg.len = msg_len;
    msg.serial_num = serial_num;
    msg.last_send_time = Gs_CurrentTime();
    prev_count = Gs_ArrayLength(conn->outgoing_messages);
    Gs_ArrayAppend(conn->outgoing_messages, &msg);
    if (prev_count + 1 == Gs_ArrayLength(conn->outgoing_messages))
        return 1;
    return 0;
}
