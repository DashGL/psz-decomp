// FUN_02073f7c - readable. matched: src/arm9/FUN_02073f7c.c
/* Return 1 if the Wi-Fi session is in an active or transitioning online state (1..5 or 7..9). */
#include <psz_action_ui.h>

int WifiSession_IsActiveState(WifiSession *session)
{
    switch (ActionUi_AsU32(session->session_state)) {
    case 0:
        return 0;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
        return 1;
    case 6:
    default:
        return 0;
    }
}
