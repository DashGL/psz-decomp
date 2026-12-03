// FUN_0202e9e0 - readable. matched: src/arm9/FUN_0202e9e0.c
/* Handle a WM link-lost indication by transitioning WCM phase or triggering a wireless reset. */
#include <psz_nns_arm_v2.h>

void WCMi_HandleWmIndication(WcmWmIndication *ind)
{
    if (ind->err_code == WCM_IND_TYPE_BEACON_LOST &&
        ind->state == WCM_IND_STATE_DISCONNECTED &&
        ind->reason == WCM_IND_REASON_LINK_LOST) {
        switch (g_WcmWork->phase) {
        case WCM_PHASE_DCF_PRE:
            WCMi_SetPhase(WCM_PHASE_TERMINATING);
            break;
        case WCM_PHASE_DCF:
        case WCM_PHASE_TERMINATING:
            WCMi_RequestReset();
            break;
        case WCM_PHASE_IRREGULAR:
            WCMi_SetPhase(WCM_PHASE_TERMINATING);
            break;
        }
    }
}
