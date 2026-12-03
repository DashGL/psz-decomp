// FUN_020db814 - readable. matched: src/arm9/FUN_020db814.c
/* Map the current DWC AC initialization sub-state to a public connection status code. */
#include "psz_upper_v5.h"

s32 DwcAc_GetConnectStatus(void)
{
    void *ac_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    s32 init_state = DwcAc_GetInitSubState();
    if (init_state < 4)
        return DwcAc_MapInitStateError(init_state);
    if (init_state < 5)
        return DwcAc_GetStep4Status();
    if (init_state == 5)
        return DwcAc_GetConnectErrorCode(ac_work);
    return DwcAc_GetFinalStatus(ac_work);
}
