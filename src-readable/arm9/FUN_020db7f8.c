// FUN_020db7f8 - readable. matched: src/arm9/FUN_020db7f8.c
/* Evaluate the DWC auto-connect result byte and return next step 18 on success or 17 on failure. */
#include "psz_upper_v3.h"

s32 DwcAc_CheckConnectStep(void)
{
    DwcAcMainWork *work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_MAIN);
    if (DwcAc_CheckConnectResult(&work->last_state) == 1)
        return DWC_AC_STEP_OK;
    return DWC_AC_STEP_FAIL;
}
