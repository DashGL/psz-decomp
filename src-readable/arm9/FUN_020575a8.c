// FUN_020575a8 - readable. matched: src/arm9/FUN_020575a8.c
/* Handle CTRDG pull-out PXI notifications by invoking the user callback and halting if requested. */
#include "psz_nitro_arm_v3.h"

void CTRDGi_CallbackForPulledOut(s32 fifotag, s32 pxi_data)
{
    if ((pxi_data & CTRDG_PXI_EVENT_MASK) == CTRDG_PXI_EVENT_PULLED_OUT) {
        if (g_CtrdgPulloutWork.is_pulled_out)
            return;
        if (g_CtrdgPulloutWork.user_callback ? g_CtrdgPulloutWork.user_callback(0) : 0)
            CTRDG_TerminateForPulledOut();
        g_CtrdgPulloutWork.is_pulled_out = 1;
        return;
    }
    OS_Terminate();
}
