// FUN_02052d74 - readable. matched: src/arm9/FUN_02052d74.c
/* Shut down Wireless Manager from READY state, unregister PXI callback, and clear work state. */
#include "psz_nitro_arm_v5.h"

s32 WM_Finish(void)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    s32 err_code = WMi_CheckInitialized();
    if (err_code) {
        OS_RestoreInterrupts(prev_irq);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    err_code = WMi_CheckStateEx(1, WM_STATE_READY);
    if (err_code)
        return err_code;
    WMi_EndInternal();
    PXI_SetFifoRecvCallback(WM_PXI_TAG, 0);
    g_WmGlobal.arm9_work = 0;
    g_WmGlobal.initialized = 0;
    OS_RestoreInterrupts(prev_irq);
    return WM_ERRCODE_SUCCESS;
}
