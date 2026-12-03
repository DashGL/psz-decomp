// FUN_020d3190 - readable. matched: src/arm9/FUN_020d3190.c
/* Create an incoming GT2 connection on a socket and initialize it to await application acceptance. */
#include "psz_upper_v3.h"

u32 Gti2_NewIncomingConnection(void *sock, Gti2Connection **out_conn, u32 remote_ip, u32 remote_port)
{
    s32 status = Gti2_NewConnectionInternal(sock, out_conn, remote_ip, remote_port);
    if (status)
        return status;
    (*out_conn)->state = GTI2_CONN_STATE_AWAITING_ACCEPT;
    (*out_conn)->initiated = 0;
    return 0;
}
