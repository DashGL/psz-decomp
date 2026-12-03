// FUN_0206846c - readable. matched: src/arm9/FUN_0206846c.c
/* Initialize the PXI soft-reset handshake and register the ARM9 reset receive callback. */
#include <psz_nitro_arm_v2.h>

void OS_InitReset(void)
{
    if (g_OSResetState.initialized)
        return;

    g_OSResetState.initialized = 1;
    PXI_Init();
    while (!PXI_IsCallbackReady(OS_RESET_PXI_TAG, PXI_PROC_ARM7)) {}
    PXI_SetFifoRecvCallback(OS_RESET_PXI_TAG, OSi_CommonCallback);
}
