// FUN_020d3424 - readable. matched: src/arm9/FUN_020d3424.c
/* Transition a GT2 connection to closed and move it from active to closed lists. */
#include "psz_upper_v5.h"

void Gti2_ConnectionCleanup(Gti2Connection *conn, ...)
{
    if (conn->state != GTI2_CONN_STATE_CLOSED) {
        conn->state = GTI2_CONN_STATE_CLOSED;
        GsTable_Remove(conn->socket->connections, UPPER5_TO_PTR(&conn));
        GsArray_Append(conn->socket->closed_connections, UPPER5_TO_PTR(&conn));
    }
}
