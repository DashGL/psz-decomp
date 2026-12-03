// FUN_020d34d4 - readable. matched: src/arm9/FUN_020d34d4.c
/* Drive one GT2 socket update tick: receive messages, process connections, and free closed ones. */
#include "psz_upper_v3.h"

void Gt2_Think(Gti2Socket *sock)
{
    if (Gti2_ReceiveMessages(sock) && Gti2_ProcessConnections(sock))
        Gti2_FreeClosedConnections(sock);
}
