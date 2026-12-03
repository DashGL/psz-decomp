// FUN_020cf07c - readable. matched: src/arm9/FUN_020cf07c.c
/* Tick GameSpy Core and process or expire every peer in the GP connection peer list. */
#include "psz_upper_v7.h"

s32 Gpi_ProcessPeers(GpiConnection **conn_ptr)
{
    GpiConnection *conn = *conn_ptr;
    GpiPeer *cur_peer;
    GsCore_Think(conn_ptr);
    cur_peer = conn->peer_list;
    while (cur_peer) {
        GpiPeer *next_peer = cur_peer->next;
        if (cur_peer->state == GP_PEER_STATE_CLOSED)
            Gpi_RemovePeer(conn_ptr, cur_peer);
        else {
            s32 peer_err = Gpi_ProcessPeer(conn_ptr, cur_peer);
            if (cur_peer->state == GP_PEER_STATE_CLOSED || peer_err || GsTime_GetCurrentSec(0) > cur_peer->timeout_sec)
                Gpi_RemovePeer(conn_ptr, cur_peer);
        }
        cur_peer = next_peer;
    }
    return GP_ERR_OK;
}
