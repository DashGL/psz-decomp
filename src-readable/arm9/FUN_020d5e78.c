// FUN_020d5e78 - readable. matched: src/arm9/FUN_020d5e78.c
/* Cancel an active NATNeg negotiation by cookie, closing its socket and marking it canceled. */
#include "psz_upper_v3.h"

void NatNeg_CancelNegotiation(s32 cookie)
{
    NatNegNegotiator *neg = NatNeg_FindNegotiator(cookie);
    if (neg) {
        if (neg->sock != NATNEG_INVALID_SOCKET)
            GsSocket_Close(neg->sock);
        neg->sock = NATNEG_INVALID_SOCKET;
        neg->state = NATNEG_STATE_CANCELED;
    }
}
