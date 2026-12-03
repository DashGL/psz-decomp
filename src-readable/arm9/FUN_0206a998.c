// FUN_0206a998 - readable. matched: src/arm9/FUN_0206a998.c
/* Initialize Touch Panel work state, wait for ARM7 PXI channel 6, and install the PXI callback. */
#include "psz_nitro_arm_v5.h"

void TP_Init(void)
{
    s32 pxi_tag;
    if (g_TpWork.initialized)
        return;
    g_TpWork.initialized = 1;
    PXI_Init();
    g_TpWork.sample_state = 0;
    g_TpWork.callback = 0;
    g_TpWork.auto_buf = 0;
    g_TpWork._pad_36 = 0;
    g_TpWork.calibrate_flg = 0;
    g_TpWork.busy_flg = 0;
    g_TpWork.err_flg = 0;
    for (pxi_tag = TP_PXI_TAG; !PXI_IsCallbackReady(pxi_tag, 1); ) {
    }
    PXI_SetFifoRecvCallback(TP_PXI_TAG, N5_FN_PTR(TPi_PxiCallback));
}
