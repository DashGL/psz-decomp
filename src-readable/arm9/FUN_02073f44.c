// FUN_02073f44 - readable. matched: src/arm9/FUN_02073f44.c
/* Return the Wi-Fi session's disconnect/error state (8 or 9), or -1 if no error is active. */
#include <psz_action_ui.h>

int NetSession_GetWifiErrorState(void)
{
    WifiSession *session = NetSession_GetWifiSession();

    if (session) {
        s32 wifi_state = session->session_state;

        if (wifi_state == NET_WIFI_STATE_ERR_SOFT)
            return wifi_state;
        if (wifi_state == NET_WIFI_STATE_ERR_HARD)
            return wifi_state;
    }
    return -1;
}
