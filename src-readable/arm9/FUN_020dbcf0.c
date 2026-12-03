// FUN_020dbcf0 - readable. matched: src/arm9/FUN_020dbcf0.c
/* Drive the DWC AC active scan and connect state machine based on AC state and WCM phase. */
#include "psz_upper_v8.h"

s32 DwcAc_PollScanPhase(void)
{
    DwcAcScanWork *scan = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    s32 ac_state = DwcAc_GetState();
    s32 wcm_phase = Upper8_WcmGetPhase();
    if (ac_state == 2 && wcm_phase == 3)
        ac_state = DwcAc_StartScanChannel(scan);
    else if (ac_state == 6)
        ac_state = DwcAc_CheckScanProgress(scan, ac_state);
    else if (wcm_phase == 3 || wcm_phase == 6) {
        ac_state = DwcAc_CheckScanProgress(scan, ac_state);
        if (ac_state != 7) {
            if (ac_state == 3)
                ac_state = DwcAc_PollActiveScan(scan);
            else if (ac_state == 4)
                ac_state = DwcAc_PollConnectStep4(scan);
            else if (ac_state == 5)
                ac_state = DwcAc_PollConnectStep5(scan);
        }
    }
    return ac_state;
}
