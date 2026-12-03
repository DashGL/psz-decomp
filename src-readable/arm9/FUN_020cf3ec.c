// FUN_020cf3ec - readable. matched: src/arm9/FUN_020cf3ec.c
/* Find a GPI peer by address and unconditionally mark its state as closed (106). */
#include "psz_upper_v2.h"

GpiPeer *Gpi_MarkPeerClosed(u32 peer_ip, u32 peer_port, u32 unused_arg, GpiConnection **conn_ptr)
{
    GpiPeer *peer = Gpi_GetPeerByAddr(conn_ptr, peer_ip, peer_port);
    if (peer)
        peer->state = GP_PEER_STATE_CLOSED;
    return peer;
}
