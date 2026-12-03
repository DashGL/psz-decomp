// FUN_020daa48 - readable. matched: src/arm9/FUN_020daa48.c
/* Advance the DWC AC state machine, cleaning up on idle/error or stepping connection logic. */
#include "psz_upper_v5.h"

s32 DwcAc_ProcessState(void)
{
    u8 status = DwcAc_GetStatus();
    if (status == DWC_AC_STATE_IDLE || status == DWC_AC_STATE_ERROR) {
        DwcAc_CleanupWork();
        return 1;
    }
    DwcAc_CheckConnectResult(&status);
    DwcAc_UpdateState(status);
    return 0;
}
