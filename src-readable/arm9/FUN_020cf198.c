// FUN_020cf198 - readable. matched: src/arm9/FUN_020cf198.c
/* Start a peer connection operation and transition the peer to the connecting state. */
#include "psz_upper_v2.h"

s32 Gpi_ConnectPeer(void *conn_ptr, GpiPeer *peer)
{
    GpiOperation *new_op;
    s32 status = Gpi_AddOperation(conn_ptr, GP_OP_TYPE_CONNECT_PEER, 0, &new_op, 0, 0, 0);
    if (!status) {
        status = Gpi_SendPeerConnectMsg(conn_ptr, peer->profile_id, new_op->id);
        if (!status) {
            peer->state = GP_PEER_STATE_CONNECTING;
            return GP_ERR_OK;
        }
    }
    return status;
}
