// FUN_020d3fe4 - readable. matched: src/arm9/FUN_020d3fe4.c
/* Handle a GT2 NACK packet by retransmitting all queued outgoing messages in the requested range. */
#include "psz_upper_v9.h"

s32 Gti2_HandleNackPacket(Gti2Connection *conn, const u8 *msg, s32 msg_len)
{
    Gti2VolatileS32 first_seq = Gti2_ReadU16BE(msg, 0);
    Gti2VolatileS32 last_seq;
    s32 count;
    s32 idx;
    if (msg_len == GTI2_NACK_SINGLE_LEN)
        last_seq = first_seq;
    else if (msg_len == GTI2_NACK_RANGE_LEN)
        last_seq = Gti2_ReadU16BE(msg, 2);
    else
        return UPPER9_BOOL_SELECT(Gti2_HandleUnrecognizedMsg(conn));
    count = Gs_ArrayLength(conn->outgoing_msgs);
    for (idx = 0; idx < count; idx++) {
        Gti2OutgoingMsg *entry = Gs_ArrayNth(conn->outgoing_msgs, idx);
        if (Gti2_SeqCompare(entry->seq, first_seq) >= 0 && Gti2_SeqCompare(entry->seq, last_seq) <= 0) {
            if (!Gti2_ResendMessage(conn, entry))
                return 0;
        }
    }
    return 1;
}
