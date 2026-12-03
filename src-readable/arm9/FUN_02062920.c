// FUN_02062920 - readable. matched: src/arm9/FUN_02062920.c
/* Register the Multiboot WM indication callback and configure default wireless lifetimes. */
#include "psz_nitro_arm_v3.h"

void MBi_SetupLifeTimeAndInd(void)
{
    MBi_ReportWmError(MB_WM_ERR_CALLBACK_ID_SET_IND, WM_SetIndCallback(N3_PTR(&g_MbWmIndCallbackSym)));
    MBi_ReportWmError(
        MB_WM_ERR_CALLBACK_ID_SET_LIFETIME,
        WM_SetLifeTime(
            &g_MbWmIndCallbackSym,
            g_MbLifeTimeDefaults.table_number,
            g_MbLifeTimeDefaults.cam_lifetime,
            g_MbLifeTimeDefaults.frame_lifetime,
            g_MbLifeTimeDefaults.mp_lifetime));
}
