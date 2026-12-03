// FUN_020d50d8 - readable. matched: src/arm9/FUN_020d50d8.c
/* Run the per-connection think pass across all connections on a GT2 socket. */
#include "psz_upper_v5.h"

s32 Gti2_ProcessConnections(Gti2Socket *sock)
{
    u32 now_ms = GsTime_CurrentMs();
    if (!GsTable_Map2(sock->connections, UPPER5_AS_CALLBACK(Gti2_ConnectionThinkCallback), &now_ms))
        return 1;
    return 0;
}
