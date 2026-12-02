// FUN_02072fec - readable. matched: src/arm9/FUN_02072fec.c
/* Allocate and construct the session handler for offline (1), local wireless (2), or wifi (3). */
#include <psz_gameplay_v5.h>

s32 NetManager_InitMode(s32 net_mode)
{
    void *session_obj;

    g_NetSessionMgr.status_a = 0;
    g_NetSessionMgr.status_b = 0;
    switch (net_mode) {
    case NET_MODE_OFFLINE:
        session_obj = psz_new_net(NET_OBJ_SIZE_OFFLINE);
        if (session_obj)
            session_obj = NetOffline_Ctor(session_obj, g_NetHeapHandle);
        g_NetSessionMgr.offline_session = session_obj;
        break;
    case NET_MODE_LOCAL:
        session_obj = psz_new_net(NET_OBJ_SIZE_LOCAL);
        if (session_obj)
            session_obj = NetLocal_Ctor(session_obj, g_NetHeapHandle);
        g_NetSessionMgr.local_session = session_obj;
        break;
    case NET_MODE_WIFI:
        session_obj = psz_new_net(NET_OBJ_SIZE_WIFI);
        if (session_obj)
            session_obj = NetWifi_Ctor(session_obj, g_NetHeapHandle);
        g_NetSessionMgr.wifi_session = session_obj;
        break;
    default:
        return 0;
    }
    g_NetSessionMgr.mode = GP5_AS_S8(net_mode);
    return 1;
}
