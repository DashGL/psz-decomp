// FUN_020c76b0 - readable. matched: src/arm9/FUN_020c76b0.c
/* Poll a DS socket and return whether it is ready to send without blocking. */
#include "psz_upper_v2.h"

u32 GsSocket_CanSend(u32 sock)
{
    u32 can_write = 0;
    if (GsSocket_PollStatus(sock, 0, &can_write, 0) == 1)
        return can_write;
    return 0;
}
