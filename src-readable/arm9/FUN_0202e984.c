// FUN_0202e984 - readable. matched: src/arm9/FUN_0202e984.c
/* Issue a one-shot asynchronous WM_Reset and transition to fatal error phase if submission fails. */
#include <psz_nns_arm_v2.h>

void WCMi_RequestReset(void)
{
    WcmWork *work = g_WcmWorkPtr;

    if (work->reset_requested)
        return;
    work->reset_requested = 1;
    if (WM_Reset(NNS2_FN_PTR(WCMi_WmResetCallback)) == WCM_WM_ERR_OPERATING)
        return;
    WCMi_SetPhase(WCM_PHASE_FATAL_ERROR);
    WCMi_NotifyAsyncResult(WCM_NOTIFY_RESULT_FAILURE, 0, 0, WCM_NOTIFY_ERR_RESET);
}
