// FUN_020d4ab0 - readable. matched: src/arm9/FUN_020d4ab0.c
/* Forward a GT2 connection's socket, IP, and port to the raw endpoint send helper. */
#include "psz_upper_v3.h"

s32 Gti2_SendEndpointLookup(Gti2Connection *conn)
{
    return Gti2_SocketSendRawTo(conn->socket, conn->ip, conn->port);
}
