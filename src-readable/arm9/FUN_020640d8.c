// FUN_020640d8 - readable. matched: src/arm9/FUN_020640d8.c
/* Invoke WM_Disable for Multiboot shutdown, reporting errors and normalizing OPERATING to 0. */
#include "psz_nitro_arm_v3.h"

s32 MBi_DisableWireless(void)
{
    s32 err_code = WM_Disable(g_MbCommWorkD.common->wm_disable_arg);
    MBi_ReportWmError(MB_WM_ERR_CALLBACK_ID_DISABLE, err_code);
    if (err_code == WM_ERRCODE_OPERATING)
        err_code = WM_ERRCODE_SUCCESS;
    return err_code;
}
