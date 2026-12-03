// FUN_0206b370 - readable. matched: src/arm9/FUN_0206b370.c
/* Initialize Power Management work state, PXI channel 8 callback, register slots, and mutex. */
#include "psz_nitro_arm_v5.h"

void PM_Init(void)
{
    s32 slot_idx;
    if (g_PmWork.initialized)
        return;
    g_PmWork.initialized = 1;
    g_PmWork.callback_ptr = 0;
    g_PmWork.callback_arg = 0;
    PXI_Init();
    while (!PXI_IsCallbackReady(PM_PXI_TAG, 1)) {
    }
    PXI_SetFifoRecvCallback(PM_PXI_TAG, N5_FN_PTR(PMi_CommonCallback));
    for (slot_idx = 0; slot_idx < PM_REG_SLOT_COUNT; slot_idx++)
        g_PmRegSlots[slot_idx].done = 0;
    OS_InitMutex(&g_PmMutex);
    g_PmWork.lcd_off_vcount = N5_HW_VBLANK_COUNT;
}
