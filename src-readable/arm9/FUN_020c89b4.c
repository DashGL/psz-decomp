// FUN_020c89b4 - readable. matched: src/arm9/FUN_020c89b4.c
/* Disconnect an active GP session from the server and reset its connection state. */
#include "psz_upper_v2.h"

void Gp_Disconnect(GpiConnection **conn_ptr)
{
    if (conn_ptr && *conn_ptr && !(*conn_ptr)->disconnected) {
        Gpi_DisconnectInternal(conn_ptr, 1);
        Gpi_ResetConnection(conn_ptr);
    }
}
