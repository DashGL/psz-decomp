// FUN_020bd430 - readable. matched: src/arm9/FUN_020bd430.c
/* Tear down peer queues, close all DWC connections, and enter disconnected state when active. */
#include <psz_engine.h>

void WifiSession_Disconnect(WifiSession *session)
{
    if (session->state) {
        WifiSession_CleanupPeers(session);
        DWC_CloseAllConnections();
        session->state = WIFI_STATE_DISCONNECTED;
    }
}
