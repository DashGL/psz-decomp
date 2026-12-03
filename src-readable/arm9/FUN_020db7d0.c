// FUN_020db7d0 - readable. matched: src/arm9/FUN_020db7d0.c
/* Return 1 when WCM is not busy and its phase is idle (0) or already disconnected (-39). */
#include "psz_upper_v5.h"

s32 DwcAc_IsWcmIdle(void)
{
    if (Upper5_WcmIsBusy())
        return 0;
    s32 wcm_phase = Upper5_WcmGetPhase();
    if (!wcm_phase || wcm_phase == DWC_AC_WCM_ERR_ALREADY)
        return 1;
    return 0;
}
