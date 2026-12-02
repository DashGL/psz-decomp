// FUN_0207381c - readable. matched: src/arm9/FUN_0207381c.c
/* Return the active Wi-Fi session object when the network session is in Wi-Fi mode. */
#include <psz_action_ui.h>

WifiSession *NetSession_GetWifiSession(void)
{
    NetSessionGlobal *net_state = g_NetSession;

    if (net_state->mode == NET_MODE_WIFI)
        return net_state->wifi_session;
    return 0;
}
