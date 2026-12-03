// FUN_020cf4a4 - readable. matched: src/arm9/FUN_020cf4a4.c
/* Find a GPI peer by address and mark its state as closed (106) when should_close is nonzero. */
#include "psz_upper_v2.h"

GpiPeer *Gpi_CondMarkPeerClosed(u32 peer_ip, u32 peer_port, u32 unused_arg, u32 should_close, GpiConnection **conn_ptr)
{
    GpiPeer *peer = Gpi_GetPeerByAddr(conn_ptr, peer_ip, peer_port);
    if (peer && should_close)
        peer->state = GP_PEER_STATE_CLOSED;
    return peer;
}
