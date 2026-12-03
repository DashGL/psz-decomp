// FUN_020dc320 - readable. matched: src/arm9/FUN_020dc320.c
/* Advance the DWC AC IP/DNS/NetCheck setup state machine while linked, or recover on unexpected WCM drop. */
#include "psz_upper_v9.h"

u32 DwcAc_ProcessNetSetup(void)
{
    s32 state = DwcAc_GetState();
    DwcAcWork *work = DwcAc_GetWork(DWC_AC_WORK_MASK_SCAN);
    if (Upper9_WcmGetPhase() == DWC_AC_WCM_PHASE_DCF) {
        switch (state) {
        case DWC_AC_STATE_NET_START:
            state = DwcAc_NetStartSoc(work);
            break;
        case DWC_AC_STATE_NET_WAIT_IP:
            state = DwcAc_NetWaitIp(work);
            break;
        case DWC_AC_STATE_NET_DNS:
            state = DwcAc_NetCheckDns();
            break;
        case DWC_AC_STATE_NET_CHECK:
            state = DwcAc_NetPollCheck(work);
            break;
        case DWC_AC_STATE_NET_FINISH:
            state = DwcAc_NetFinish(work);
            break;
        case DWC_AC_STATE_NET_RETRY:
            state = DwcAc_NetShutdownSoc();
            break;
        }
    } else {
        switch (state) {
        case DWC_AC_STATE_NET_FINISH:
            state = DwcAc_NetFinish(work);
            break;
        case DWC_AC_STATE_NET_RETRY:
            state = DwcAc_NetShutdownSoc();
            break;
        case DWC_AC_STATE_NET_CHECK:
            DwcNetCheck_Abort();
            DwcNetCheck_Finish();
        default:
            state = DWC_AC_STATE_NET_RETRY;
            work->ap_status[work->cur_ap_idx].connect_err = 2;
            break;
        }
    }
    return state;
}
