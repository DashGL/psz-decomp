// FUN_020d5544 - readable. matched: src/arm9/FUN_020d5544.c
/* Process pending NAT negotiation traffic on a socket descriptor. */
#include "psz_upper_v1.h"

s32 NatNeg_ProcessSocket(s32 sock, void *state)
{
    return NatNeg_ProcessSocketInternal(sock, state);
}
