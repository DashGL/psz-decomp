// FUN_020d3e84 - readable. matched: src/arm9/FUN_020d3e84.c
/* Start a GT2 connection's pending-ACK timer on first trigger and record the current timestamp. */
#include "psz_upper_v3.h"

u32 Gti2_BeginAckTimer(Gti2Connection *conn)
{
    u32 pending = conn->ack_pending;
    if (!pending) {
        conn->ack_pending = 1;
        pending = GsTime_CurrentMs();
        conn->ack_start_time = pending;
    }
    return pending;
}
