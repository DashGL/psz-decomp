// FUN_020d3850 - readable. matched: src/arm9/FUN_020d3850.c
/* Retire acknowledged outgoing reliable GT2 messages up to ack_seq and compact the send buffer. */
#include "psz_upper_v9.h"

s32 Gti2_HandleAck(Gti2Connection *conn, s32 ack_seq)
{
    s32 msg_count = Gs_ArrayLength(conn->outgoing_msgs);
    s32 idx;
    s32 first_offset;

    if (!msg_count)
        return 1;
    for (idx = 0; idx < msg_count; idx++) {
        Gti2OutgoingMsg *msg = Gs_ArrayNth(conn->outgoing_msgs, idx);
        if (Gti2_SeqCompare(msg->seq, ack_seq) >= 0)
            break;
    }
    if (!idx)
        return 1;
    while (idx--)
        Gs_ArrayDeleteAt(conn->outgoing_msgs, idx);
    msg_count = Gs_ArrayLength(conn->outgoing_msgs);
    if (!msg_count) {
        conn->outgoing_buf.len = 0;
        return 1;
    }
    first_offset = ((Gti2OutgoingMsg *)Gs_ArrayNth(conn->outgoing_msgs, 0))->offset;
    for (idx = 0; idx < msg_count; idx++) {
        Gti2OutgoingMsg *msg = Gs_ArrayNth(conn->outgoing_msgs, idx);
        msg->offset -= first_offset;
    }
    Gti2_BufferShorten(&conn->outgoing_buf, 0, first_offset);
    return 1;
}
