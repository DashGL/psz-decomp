// FUN_020d651c - readable. matched: src/arm9/FUN_020d651c.c
/* Run periodic QR2 keepalive, heartbeat, and client-message expiration checks. */
#include "psz_upper_v5.h"

void Qr2_Think(Qr2Rec *rec)
{
    if (!rec)
        rec = g_Qr2DefaultRec;
    if (rec->listed_state)
        Qr2_CheckSendKeepAlive(rec);
    Qr2_CheckSendHeartbeat(rec);
    Qr2_ExpireClientMessages(rec);
}
