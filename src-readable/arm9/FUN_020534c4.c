// FUN_020534c4 - readable. matched: src/arm9/FUN_020534c4.c
/* Register the Wireless Manager indication callback while interrupts are masked. */
#include "psz_nitro_arm_v3.h"

s32 WM_SetIndCallback(WMCallbackFunc callback)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    s32 err_code = WMi_CheckInitialized();
    if (err_code) {
        OS_RestoreInterrupts(prev_irq);
        return err_code;
    }
    WM_GetSystemWork()->ind_cb = callback;
    OS_RestoreInterrupts(prev_irq);
    return WM_ERRCODE_SUCCESS;
}
