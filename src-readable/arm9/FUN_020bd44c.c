// FUN_020bd44c - readable. matched: src/arm9/FUN_020bd44c.c
/* Tick Wi-Fi session keepalive (every 450 frames), pump DWC, and drop peers idle > 1050 frames. */
#include "psz_upper_v7.h"

#ifdef __cplusplus
extern "C" {
#endif

void WifiSession_TickKeepalive(UpperWifiSession *session)
{
    s32 peer_idx;
    session->heartbeat_timer++;
    if (session->heartbeat_timer > UPPER_WIFI_HEARTBEAT_TICKS) {
        u8 hb_pkt[4];
        session->heartbeat_timer = 0;
        NetPkt_InitHeader(hb_pkt);
        NetPkt_SetHeaderFields(hb_pkt, 0, 0, 4);
        hb_pkt[1] = session->get_heartbeat_tag();
        WifiSession_SendPacket(session, hb_pkt);
    }
    WifiSession_ProcessRecv(session);
    Dwc_Process();
    for (peer_idx = 0; peer_idx < UPPER_WIFI_MAX_PEERS; peer_idx++) {
        if (peer_idx != session->own_aid &&
            session->peer_active[peer_idx] == 1 &&
            session->timeout_enabled) {
            session->peer_idle_ticks[peer_idx]++;
            if (session->peer_idle_ticks[peer_idx] > UPPER_WIFI_PEER_TIMEOUT_TICKS)
                WifiSession_DropIdlePeer(session, peer_idx);
        }
    }
}

#ifdef __cplusplus
}
#endif
