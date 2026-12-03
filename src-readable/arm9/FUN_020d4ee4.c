// FUN_020d4ee4 - readable. matched: src/arm9/FUN_020d4ee4.c
/* Unlink a GT2 connection from its socket's active table or closed list when safe to free. */
#include "psz_upper_v8.h"

void Gti2_FreeConnection(Gti2Connection *conn)
{
    if (conn->free_at_accept || conn->callback_level)
        return;
    if (conn->state == GTI2_STATE_CLOSED) {
        s32 count = Gs_ArrayLength(conn->socket->closed_connections);
        s32 idx;
        for (idx = 0; idx < count; idx++) {
            if (conn == *(Gti2Connection **)Gs_ArrayNth(conn->socket->closed_connections, idx)) {
                Gs_ArrayDeleteAt(conn->socket->closed_connections, idx);
                return;
            }
        }
    } else
        Gs_TableRemove(conn->socket->connections, &conn);
}
