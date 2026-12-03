// FUN_020d5104 - readable. matched: src/arm9/FUN_020d5104.c
/* Release all queued closed connection objects on a GT2 socket in reverse order. */
#include "psz_upper_v3.h"

void Gti2_FreeClosedConnections(Gti2Socket *sock)
{
    s32 idx = GsArray_GetLength(sock->closed_connections) - 1;
    if (idx >= 0) {
        do {
            void *closed_conn = UPPER_ARRAY_NTH_PTR(sock->closed_connections, idx);
            Gti2_FreeConnectionObject(closed_conn);
        } while (--idx >= 0);
    }
}
