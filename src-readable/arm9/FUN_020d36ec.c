// FUN_020d36ec - readable. matched: src/arm9/FUN_020d36ec.c
/* Non-reentrantly close every connection registered in a GT2 socket's connection hash table. */
#include "psz_upper_v3.h"

void Gt2_CloseAllConnections(Gti2Socket *sock)
{
    if (g_Gt2CloseGuardFlag != 1) {
        g_Gt2CloseGuardFlag = 1;
        GsTable_Map(sock->connections, Gti2_CloseConnectionCallback, 0);
        g_Gt2CloseGuardFlag = 0;
    }
}
