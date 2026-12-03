// FUN_020cef64 - readable. matched: src/arm9/FUN_020cef64.c
/* Advance a single GP peer connection handshake, process incoming messages, and check timeouts. */
#include "psz_upper_v7.h"

s32 Gpi_ProcessPeer(GpiConnection **conn_ptr, GpiPeer *peer)
{
    s32 peer_state = peer->state;
    s32 proc_err = GP_ERR_OK;
    if (peer_state == GP_PEER_STATE_NONE)
        return GP_ERR_NETWORK;
    if (peer_state != GP_PEER_STATE_CONNECTED) {
        if (peer->initiated)
            proc_err = Gpi_PeerConnectHandshake(conn_ptr, peer);
        else
            proc_err = Gpi_PeerAcceptHandshake(conn_ptr, peer);
    }
    if (proc_err == GP_ERR_OK && peer->state == GP_PEER_STATE_CONNECTED) {
        proc_err = Gpi_ProcessPeerMessages(conn_ptr, peer);
        Gpi_CheckPeerMessageTimeouts(conn_ptr, peer);
    }
    return proc_err;
}
