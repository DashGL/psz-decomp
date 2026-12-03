// FUN_020d3834 - readable. matched: src/arm9/FUN_020d3834.c
/* Transmit a GT2 challenge message if the connection's socket endpoint check succeeds. */
#include "psz_upper_v3.h"

s32 Gti2_SendChallengeMessage(Gti2Connection *conn)
{
    if (Gti2_SendEndpointLookup(conn))
        return Gti2_SendAppMessage(conn, GTI2_MSG_TYPE_CHALLENGE, GTI2_MSG_CHALLENGE_LEN);
    return 0;
}
