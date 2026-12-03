// FUN_020cf1d0 - readable. matched: src/arm9/FUN_020cf1d0.c
/* Look up a peer profile's buddy IP/port, initiate GT2 peer connection, and advance peer state. */
#include "psz_upper_v7.h"

s32 Gpi_StartPeerConnect(GpiConnection **conn_ptr, GpiPeer *peer)
{
    GpiProfile *profile;
    s32 conn_state;
    GpiConnection *conn = *conn_ptr;
    if (!Gpi_GetProfile(conn_ptr, peer->profile_id, &profile)) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrPeerConnect);
        return GP_ERR_NETWORK;
    }
    if (profile->buddy_status_info) {
        GsCore_GetConnState(profile->buddy_status_info->buddy_ip, profile->buddy_status_info->buddy_port, &conn_state);
        if ((conn_state != 1 || conn_state) &&
            GsCore_Connect(profile->buddy_status_info->buddy_ip, profile->buddy_status_info->buddy_port, conn->peer_header, GP_PEER_CONNECT_TIMEOUT_MS) != GP_PEER_GT2_CONNECT_OK) {
            Gpi_SetError(conn_ptr, GP_ERR_CODE_SEND_FAIL, g_GpiErrPeerCommStart);
            Gpi_CallErrorCallback(conn_ptr, GP_ERR_NETWORK, 0);
            return GP_ERR_NETWORK;
        }
        peer->ip = profile->buddy_status_info->buddy_ip;
        peer->port = profile->buddy_status_info->buddy_port;
    }
    peer->state = GP_PEER_STATE_CONNECTING;
    return GP_ERR_OK;
}
