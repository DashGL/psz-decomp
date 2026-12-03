// FUN_020cf0d8 - readable. matched: src/arm9/FUN_020cf0d8.c
/* Look up a GPI peer in a connection's peer list by profile ID. */
#include "psz_upper_v2.h"

GpiPeer *Gpi_GetPeerByProfile(GpiConnection **conn_ptr, u32 profile_id)
{
    GpiPeer *peer = (*conn_ptr)->peer_list;
    while (peer) {
        if (peer->profile_id == profile_id)
            return peer;
        peer = peer->next;
    }
    return 0;
}
