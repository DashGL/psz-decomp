// FUN_020dcca4 - readable. matched: src/arm9/FUN_020dcca4.c
/* Mark the DWC BM WCM work state for cleanup, clear the global pointer, and clean up WCM. */
#include "psz_upper_v5.h"

s32 DwcBm_CleanupWcm(void *wcm_buf)
{
    s32 wcm_status;
    if (!wcm_buf)
        return -1;
    g_DwcBmWcmWork->state = DWC_BM_WCM_STATE_CLEANUP;
    g_DwcBmWcmWork = 0;
    wcm_status = Upper5_WcmCleanup(wcm_buf);
    if (wcm_status == DWC_BM_WCM_RESULT_BUSY)
        wcm_status = 0;
    return wcm_status;
}
