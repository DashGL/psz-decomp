// FUN_020572d4 - readable. matched: src/arm9/FUN_020572d4.c
/* Initialize the Slot-2 Game Pak (CTRDG) subsystem, PXI callbacks, and background task thread. */
#include "psz_nitro_arm_v5.h"

void CTRDG_Init(void)
{
    if (g_CtrdgCommon.initialized)
        return;
    g_CtrdgCommon.initialized = 1;
    CTRDGi_InitCommon();
    g_CtrdgCommon.pullout_flag = 0;
    PXI_Init();
    while (!PXI_IsCallbackReady(CTRDG_PXI_TAG_COMMON, 1)) {
    }
    PXI_SetFifoRecvCallback(CTRDG_PXI_TAG_COMMON, N5_FN_PTR(CTRDGi_CallbackForInitModule));
    CTRDGi_InitModuleInfo();
    PXI_SetFifoRecvCallback(CTRDG_PXI_TAG_COMMON, 0);
    PXI_SetFifoRecvCallback(CTRDG_PXI_TAG_COMMON, N5_FN_PTR(CTRDGi_CallbackForCommon));
    g_CtrdgCommon.pullout_callback = 0;
    CTRDGi_InitTaskThread(&g_CtrdgTaskWork);
    PXI_SetFifoRecvCallback(CTRDG_PXI_TAG_PULLED_OUT, N5_FN_PTR(CTRDGi_CallbackForPulledOut));
    CTRDG_Enable(0);
}
