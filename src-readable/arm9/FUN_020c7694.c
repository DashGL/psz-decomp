// FUN_020c7694 - readable. matched: src/arm9/FUN_020c7694.c
/* Poll a DS socket and return whether data is ready to receive. */
#include "psz_upper_v2.h"

u32 GsSocket_CanReceive(u32 sock)
{
    u32 can_read = 0;
    if (GsSocket_PollStatus(sock, &can_read, 0, 0) == 1)
        return can_read;
    return 0;
}
