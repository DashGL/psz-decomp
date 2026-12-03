// FUN_020cf0f8 - readable. matched: src/arm9/FUN_020cf0f8.c
/* Look up a GPI peer in a connection's peer list by IPv4 address and port. */
#include "psz_upper_v2.h"

GpiPeer *Gpi_GetPeerByAddr(GpiConnection **conn_ptr, u32 peer_ip, u32 peer_port)
{
    GpiConnection *conn = *conn_ptr;
    GpiPeer *peer;
    if (!peer_ip && !peer_port)
        return 0;
    peer = conn->peer_list;
    while (peer) {
        if (peer->ip == peer_ip && peer->port == peer_port)
            return peer;
        peer = peer->next;
    }
    return 0;
}
