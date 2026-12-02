// FUN_020748ec - readable. matched: src/arm9/FUN_020748ec.c
/* Return 1 when the Wi-Fi session is in ready state 5 and the global link state is 1. */
#include <psz_action_ui.h>

int WifiSession_IsOnlineReady(WifiSession *session)
{
    if (session->session_state == NET_WIFI_STATE_READY
        && GameConfig_GetLinkState(ActionUi_PtrOf(g_GameLinkConfig)) == 1)
        return 1;
    return 0;
}
