// FUN_02073120 - readable. matched: src/arm9/FUN_02073120.c
/* Return the active peer count for the current network mode (offline, local wireless, or Wi-Fi). */
#include <psz_gameplay_v4.h>

s32 NetSession_GetActivePeerCount(void)
{
    NetSessionGlobal *sess = &g_NetSession;

    switch (sess->mode) {
    case NET_MODE_OFFLINE:
        return 1;
    case NET_MODE_LOCAL:
        if (sess->local_session)
            return Gp4_NetLocalGetPeerCount(sess->local_session);
        break;
    case NET_MODE_WIFI:
        if (sess->wifi_session)
            return Gp4_NetWifiGetPeerCount(sess->wifi_session);
        break;
    }
    return 0;
}
