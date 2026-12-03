// FUN_02056d08 - readable. matched: src/arm9/FUN_02056d08.c
/* Handle ARM7 card-pullout PXI notifications, invoking the user callback or terminating. */
#include "psz_nitro_arm_v4.h"

void CARDi_OnPulledOutPxi(s32 tag, s32 data, s32 err)
{
    if ((data & CARD_PULLOUT_PXI_MASK) == CARD_PULLOUT_PXI_EVENT) {
        if (!g_CardPullout.is_pulled_out) {
            s32 should_halt = 1;
            g_CardPullout.is_pulled_out = 1;
            if (g_CardPullout.user_callback)
                should_halt = g_CardPullout.user_callback();
            if (should_halt)
                CARD_TerminateForPulledOut();
        }
    } else
        OS_Terminate();
}
