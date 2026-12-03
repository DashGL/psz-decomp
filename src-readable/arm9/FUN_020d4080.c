// FUN_020d4080 - readable. matched: src/arm9/FUN_020d4080.c
/* Validate a GT2 pong payload, compute round-trip latency, and fire the ping callback. */
#include "psz_upper_v8.h"

s32 Gti2_HandlePong(Gti2Connection *conn, const u8 *msg, s32 msg_len)
{
    s32 sent_time;
    s32 now;
    if (!conn->callbacks.ping)
        return 1;
    if (msg_len != GTI2_PING_PACKET_LEN)
        return 1;
    if (Upper8_MemCmp(msg, g_Gti2PingTimeTag, GTI2_PING_TAG_LEN))
        return 1;
    UPPER8_COPY_U32_BYTES(&sent_time, msg + GTI2_PING_TAG_LEN);
    now = Gs_CurrentTime();
    if (Gti2_PingCallback(conn, now - sent_time))
        return 1;
    return 0;
}
