// FUN_020d3314 - readable. matched: src/arm9/FUN_020d3314.c
/* Resend any unacknowledged outgoing GT2 messages older than the resend timeout. */
#include "psz_upper_v5.h"

s32 Gti2_ResendUnackedMessages(Gti2Connection *conn, u32 now_ms)
{
    s32 msg_count = GsArray_GetLength(conn->outgoing_messages);
    s32 msg_idx;
    for (msg_idx = 0; msg_idx < msg_count; msg_idx++) {
        Gti2OutgoingMsg *msg = GsArray_Nth(conn->outgoing_messages, msg_idx);
        if (now_ms - msg->last_send_time > GTI2_RESEND_TIMEOUT_MS) {
            if (!Gti2_ResendMessage(conn, msg))
                return 0;
        }
    }
    return 1;
}
