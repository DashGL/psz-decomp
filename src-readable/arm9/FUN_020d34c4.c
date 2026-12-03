// FUN_020d34c4 - readable. matched: src/arm9/FUN_020d34c4.c
/* Close all active connections on a GT2 socket and release the socket object. */
#include "psz_upper_v3.h"

void Gt2_CloseSocket(Gti2Socket *sock)
{
    Gt2_CloseAllConnections(sock);
    Gti2_FreeSocketInternal(sock);
}
