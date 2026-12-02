// FUN_02073434 - readable. matched: src/arm9/FUN_02073434.c
/* Report whether the active network session is connected and ready for field play. */
#include <psz_gameplay_v4.h>

s32 NetSession_IsReadyForField(void)
{
    if (Gp4_NetIsSessionActive()) {
        switch (g_NetSession.mode) {
        case NET_MODE_LOCAL:
            if (g_NetSession.local_session)
                return g_NetSession.local_session->state == NET_LOCAL_STATE_READY;
            break;
        case NET_MODE_WIFI:
            return Gp4_NetWifiIsReady();
        }
    }
    return 0;
}
