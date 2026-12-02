// FUN_0207315c - readable. matched: src/arm9/FUN_0207315c.c
/* Return the maximum peer capacity for the active network session mode. */
#include <psz_gameplay_v4.h>

s32 NetSession_GetMaxPeerCount(void)
{
    NetSessionGlobal *sess = &g_NetSession;

    switch (sess->mode) {
    case NET_MODE_OFFLINE:
        return 1;
    case NET_MODE_LOCAL:
        if (sess->local_session)
            return Gp4_NetLocalGetMaxPeers(sess->local_session);
        break;
    case NET_MODE_WIFI:
        if (sess->wifi_session)
            return Gp4_NetWifiGetMaxPeers(sess->wifi_session);
        break;
    }
    return 0;
}
