// FUN_020ca9a8 - readable. matched: src/arm9/FUN_020ca9a8.c
/* Send a GameSpy GP message to a buddy over a direct peer connection, establishing one or falling back via server. */
#include "psz_game_v10.h"

int GpPeer_SendMessage(void *conn, int profile_id, int msg_type, const char *body, int send_mode, int flags)
{
    G10GpProfileNode *profile;
    G10GpPeerNode *peer = G10_GpFindPeerByProfile(conn, profile_id);

    if (!peer) {
        if (!G10_GpLookupProfile(conn, profile_id, &profile) || !profile->info || !profile->info->port) {
            if (send_mode == G10_GP_SEND_DIRECT_ONLY)
                return G10_GP_RESULT_PARAM_ERROR;
            return G10_GpNotifyPeerMsg(conn, profile_id, msg_type, G10_AS_INT(body));
        }
        peer = G10_GpAllocPeerNode(conn, profile_id, 1);
        if (!peer)
            return G10_GP_RESULT_MEM_ERROR;
        if (!profile->peer_sig) {
            int status = G10_GpPeerConnectDirect(conn, peer);
            if (status)
                return status;
        } else {
            int status = G10_GpPeerConnectNat(conn, peer);
            if (status)
                return status;
        }
    } else if (peer->state == G10_GP_PEER_STATE_DISCONNECTED && G10_GpLookupProfile(conn, profile_id, &profile)) {
        G10GpBuddyInfo *info = profile->info;
        if (info)
            info->port = 0;
        if (send_mode == G10_GP_SEND_DIRECT_ONLY)
            return G10_GP_RESULT_PARAM_ERROR;
        if (msg_type < G10_GP_PEER_TYPE_THRESHOLD)
            return G10_GpNotifyPeerMsg(conn, profile_id, msg_type, G10_AS_INT(body));
    }
    if (flags)
        G10_GpPeerSetFlags(peer, flags);
    {
        int status = GpPeer_QueueMessage(conn, peer, msg_type, body);
        if (status)
            return status;
        return G10_GP_RESULT_OK;
    }
}
