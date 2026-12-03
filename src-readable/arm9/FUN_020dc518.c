// FUN_020dc518 - readable. matched: src/arm9/FUN_020dc518.c
/* Poll WCM disconnect completion, returning state 9 when idle or 11 while still busy. */
#include "psz_upper_v5.h"

s32 DwcAc_PollDisconnectState(void)
{
    s32 wcm_phase;
    if (Upper5_WcmIsBusy())
        return DWC_AC_STATE_DISCONN_FAIL;
    wcm_phase = Upper5_WcmGetPhase();
    if (!wcm_phase || wcm_phase == DWC_AC_WCM_ERR_ALREADY)
        return DWC_AC_STATE_DISCONN_OK;
    return DWC_AC_STATE_DISCONN_FAIL;
}
