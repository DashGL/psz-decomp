// FUN_02073198 - readable. matched: src/arm9/FUN_02073198.c
/* Return the local player's network slot index for the active session, or -1 if unavailable. */
#include <psz_gameplay_v4.h>

s32 NetSession_GetLocalSlotIndex(void)
{
    NetSessionGlobal *sess = &g_NetSession;

    switch (sess->mode) {
    case NET_MODE_OFFLINE:
        if (sess->offline_session)
            return 0;
        break;
    case NET_MODE_LOCAL:
        if (sess->local_session)
            return sess->local_session->local_slot_id;
        break;
    case NET_MODE_WIFI:
        if (sess->wifi_session)
            return NetWifiSession_GetLocalPeerId(sess->wifi_session);
        break;
    }
    return NET_SLOT_NONE;
}
