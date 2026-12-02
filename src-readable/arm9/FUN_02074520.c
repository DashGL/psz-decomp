// FUN_02074520 - readable. matched: src/arm9/FUN_02074520.c
/* Transition an active Wi-Fi session into soft or hard error state, reset ZoneCards, and log the error. */
#include <psz_action_ui.h>

void NetSession_HandleDisconnectError(int err_code, int err_mode)
{
    WifiSession *session = NetSession_GetWifiSession();

    if (session) {
        int next_state = NET_WIFI_STATE_ERR_HARD;

        switch (err_mode) {
        case 0:
            next_state = NET_WIFI_STATE_ERR_SOFT;
            break;
        case 1:
        case 2:
            next_state = NET_WIFI_STATE_ERR_SOFT;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        }
        ZoneCard_ResetAll();
        session->session_state = next_state;
        NetSession_RecordError(err_code, err_mode);
    }
}
