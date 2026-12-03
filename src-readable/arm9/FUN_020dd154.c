// FUN_020dd154 - readable. matched: src/arm9/FUN_020dd154.c
/* Initialize DWC account user data from NVRAM, restore dirty backups, and register GameSpy allocators. */
#include "psz_upper_v9.h"

s32 DwcAcc_InitUserData(void *user_work)
{
    s32 status = 0;
    s32 nvram_res;
    Upper9_SetNewHandler(UPPER9_FN_TO_VOID(Upper9_DefaultNewHandler));
    nvram_res = Dwc_InitNvramWork(user_work);
    if (Dwc_IsNvramDirty()) {
        Dwc_ResetNvramBackup(user_work);
        status = 1;
    }
    if (nvram_res < 0) {
        if (status)
            status = 2;
        else
            status = 3;
    } else {
        if (status)
            status = 1;
        else
            status = 0;
    }
    Gs_SetMemCallbacks(g_DwcGsMallocSym, g_DwcGsReallocSym, g_DwcGsFreeSym, g_DwcGsMemAlignSym);
    return status;
}
