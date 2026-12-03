// FUN_020d33f0 - readable. matched: src/arm9/FUN_020d33f0.c
/* Close a GT2 connection either hard immediately or gracefully via a close packet. */
#include "psz_upper_v5.h"

void Gti2_CloseConnection(Gti2Connection *conn, s32 hard_close)
{
    if (hard_close) {
        if (conn->state >= GTI2_CONN_STATE_CLOSED)
            return;
        Gti2_ConnectionCleanup(conn);
        Gti2_SendEndpointLookup(conn);
        Gti2_SendClosedCallback(conn, 0);
        Gti2_FreeConnectionObject(conn);
        return;
    }
    conn->state = GTI2_CONN_STATE_CLOSING;
    Gti2_SendClosePacket(conn);
}
