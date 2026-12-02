// FUN_020731d8 - readable. matched: src/arm9/FUN_020731d8.c
/* Return the host player's network slot index for the active session, or -1 if unavailable. */
#include <psz_gameplay_v4.h>

s32 NetSession_GetHostSlotIndex(void)
{
    NetSessionGlobal *sess = &g_NetSession;

    switch (sess->mode) {
    case NET_MODE_OFFLINE:
        if (sess->offline_session)
            return 0;
        break;
    case NET_MODE_LOCAL:
        if (sess->local_session)
            return 0;
        break;
    case NET_MODE_WIFI:
        if (sess->wifi_session)
            return Gp4_NetWifiGetHostSlot(sess->wifi_session);
        break;
    }
    return NET_SLOT_NONE;
}
