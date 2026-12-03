// FUN_020d4d60 - readable. matched: src/arm9/FUN_020d4d60.c
/* Free a GT2 socket and its tables, or defer closure while callbacks are active. */
#include "psz_upper_v5.h"

void Gti2_FreeSocketInternal(Gti2Socket *sock)
{
    if (sock->callback_level) {
        sock->close_pending = 1;
        return;
    }
    GsSocket_Close(sock->sock);
    GsTable_Free(sock->connections);
    GsArray_Free(sock->closed_connections);
    GsMem_Free(sock);
    GsSocket_ShutdownSystem();
}
