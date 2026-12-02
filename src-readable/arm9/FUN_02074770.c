// FUN_02074770 - readable. matched: src/arm9/FUN_02074770.c
/* Clear Wi-Fi peer statistics and notify the remote peer count when operating in peer role. */
#include <psz_gameplay_v4.h>

void NetWifiSession_ResetPeerStats(NetWifiSession *session)
{
    MI_CpuFill8(&session->peer_stats, 0, sizeof(NetPeerStatsBlock));
    if (session->net_role == NET_WIFI_ROLE_PEER) {
        session->peer_stats.remote_count = Gp4_NetWifiGetMaxPeers(session) - 1;
        if (session->peer_stats.remote_count >= 1)
            Gp4_WifiNotifyPeerCount(session->peer_stats.remote_count, 0);
    }
}
