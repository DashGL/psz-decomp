// FUN_020dc48c - readable. matched: src/arm9/FUN_020dc48c.c
/* Poll DWC net-check completion, recording error 3 and returning step 17 when done or 14 to retry. */
#include "psz_upper_v3.h"

s32 DwcAc_PollNetCheckState(void)
{
    if (DwcNetcheck_IsComplete(DwcAc_GetSubBuffer(DWC_AC_SUBBUF_NETCHECK))) {
        DwcAc_SetErrorAndStatus(DWC_AC_ERR_NETCHECK_FAIL);
        return DWC_AC_STEP_FAIL;
    }
    return DWC_AC_STEP_RETRY;
}
