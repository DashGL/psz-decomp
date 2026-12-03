// FUN_020d33a8 - readable. matched: src/arm9/FUN_020d33a8.c
/* Advance all periodic timers for a GT2 connection (timeout, resend, keepalive, ack). */
#include "psz_upper_v8.h"

s32 Gti2_ConnectionThink(Gti2Connection *conn, u32 now)
{
    if (Gti2_CheckConnectionTimeout(conn, now) == 0)
        return 0;
    if (Gti2_CheckResend(conn, now) == 0)
        return 0;
    if (Gti2_CheckSendKeepAlive(conn, now) == 0)
        return 0;
    if (Gti2_CheckPendingAck(conn, now))
        return 1;
    return 0;
}
