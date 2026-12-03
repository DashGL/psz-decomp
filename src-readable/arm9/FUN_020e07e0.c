// FUN_020e07e0 - readable. matched: src/arm9/FUN_020e07e0.c
/* Drive one step of the DWC internet connection and backup-manager connection test state machine. */
#include "psz_upper_v9.h"

void DwcInet_Process(void)
{
    DwcInetWork *work = g_DwcInetGlobal.work;
    if (!work)
        return;
    switch (work->test_state) {
    case DWC_INET_TEST_RUNNING:
        work->ac_result = 0;
        g_DwcInetGlobal.work->test_state = DwcBm_ProcessTest();
        break;
    case DWC_INET_TEST_DONE:
        DwcBm_FinishTest();
        work = g_DwcInetGlobal.work;
        DwcInet_ConnectAp(work->ssid, work->wep_key, work->wep_mode, work->extra, DWC_INET_EXTRA_LEN);
        g_DwcInetGlobal.work->test_state = 0;
        break;
    case DWC_INET_TEST_FAILED:
        DwcBm_FinishTest();
        g_DwcInetGlobal.work->ac_result = -1;
        g_DwcInetGlobal.work->connect_failed = 1;
    case DWC_INET_TEST_ABORTED:
        return;
    default:
        if (work->state == DWC_INET_STATE_CONNECTING)
            g_DwcInetGlobal.work->ac_result = DwcAc_Process();
        else if (work->state == DWC_INET_STATE_CONNECTED) {
            if (work->link_active && Upper9_WcmGetPhase() != DWC_AC_WCM_PHASE_DCF) {
                g_DwcInetGlobal.work->link_active = 0;
                g_DwcInetGlobal.work->state = DWC_INET_STATE_DISCONNECTED;
            }
        }
        break;
    }
}
