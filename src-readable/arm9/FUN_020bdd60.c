// FUN_020bdd60 - readable. matched: src/arm9/FUN_020bdd60.c
/* Disconnect self or hard-close a remote peer connection and broadcast a kick notification. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void DwcSession_KickPeer(DwcSessionKickCpp *session, s32 peer_aid)
{
    if (peer_aid >= 0 && peer_aid < WM_MAX_PEERS) {
        if (peer_aid == session->local_aid)
            session->DisconnectSelf();
        else {
            DwcKickPacket kick_pkt;

            DwcLib_CloseConnectionHard(ENG5_BYTE_TO_U8(peer_aid));
            DwcSession_OnPeerKicked(session, peer_aid);
            NetPkt_InitHeader(&kick_pkt);
            kick_pkt.target_aid = 0;
            ENG5_CLEAR_ARRAY(kick_pkt.padding, sizeof(kick_pkt.padding));
            NetPkt_SetFields(&kick_pkt, 0, 2, DWC_KICK_PKT_BYTES);
            kick_pkt.target_aid = peer_aid;
            NetBase_BroadcastPacket(&kick_pkt);
        }
    }
}

#ifdef __cplusplus
}
#endif
