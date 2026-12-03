// FUN_020d3174 - readable. matched: src/arm9/FUN_020d3174.c
/* Create an outgoing GT2 connection on a socket and initialize it to the connecting state. */
#include "psz_upper_v3.h"

u32 Gti2_NewOutgoingConnection(void *sock, Gti2Connection **out_conn, u32 remote_ip, u32 remote_port)
{
    s32 status = Gti2_NewConnectionInternal(sock, out_conn, remote_ip, remote_port);
    if (status)
        return status;
    (*out_conn)->state = GTI2_CONN_STATE_CONNECTING;
    (*out_conn)->initiated = 1;
    return 0;
}
