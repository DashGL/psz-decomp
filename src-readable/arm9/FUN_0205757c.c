// FUN_0205757c - readable. matched: src/arm9/FUN_0205757c.c
/* Handle CTRDG module-init PXI replies by setting the ready flag, or terminate on unexpected event. */
#include "psz_nitro_arm_v3.h"

void CTRDGi_CallbackForInitModule(u32 fifotag, u32 pxi_data)
{
    if ((pxi_data & CTRDG_PXI_EVENT_MASK) == CTRDG_PXI_EVENT_INIT_DONE)
        g_CtrdgModuleInitDone = 1;
    else
        OS_Terminate();
}
