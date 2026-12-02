// FUN_020bd1e8 - readable. matched: src/arm9/FUN_020bd1e8.c
/* Shut down DWC FriendsMatch and reset all peer connection, timeout, and bitrate fields. */
#include <psz_engine_v4.h>

void DwcSession_ResetConnection(DwcSession *session)
{
    s32 peer_idx;

    DWC_ShutdownFriendsMatch();
    session->profile_id = NET_AID_NONE;
    session->_unk4c = 0;
    session->_unk50 = 0;
    session->error_code = 0;
    for (peer_idx = 0; peer_idx < NET_MAX_PEERS; peer_idx++) {
        session->peer_connected[peer_idx] = 0;
        session->peer_timeout[peer_idx] = 0;
    }
    session->_unk_f1c = 0;
    session->local_aid = NET_AID_NONE;
    DwcSession_ClearPeers(session);
    session->state = DWC_STATE_IDLE;
    if ((session->bitrate_flags + 1) & 1)
        session->bitrate_shift >>= 8;
}
