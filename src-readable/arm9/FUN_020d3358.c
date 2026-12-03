// FUN_020d3358 - readable. matched: src/arm9/FUN_020d3358.c
/* Flush a pending GT2 acknowledgment once the ack delay threshold has elapsed. */
#include "psz_upper_v5.h"

s32 Gti2_CheckPendingAck(Gti2Connection *conn, u32 now_ms)
{
    if (!conn->pending_ack)
        return 1;
    if (now_ms - conn->pending_ack_time > GTI2_PENDING_ACK_TIMEOUT_MS && !Gti2_SendPendingAck(conn, now_ms - conn->pending_ack_time))
        return 0;
    return 1;
}
