// FUN_02056d6c - readable. matched: src/arm9/FUN_02056d6c.c
/* Stop all DMA channels and power off or halt ARM9/ARM7 when the DS Game Card is pulled out. */
#include "psz_nitro_arm_v5.h"

void CARD_TerminateForPulledOut(void)
{
    s32 need_halt_pxi = 1;
    MI_StopDma(0);
    MI_StopDma(need_halt_pxi);
    MI_StopDma(2);
    MI_StopDma(3);
    if ((N5_HW_BOOT_CHECK_INFO_FLAGS & CARD_BOOT_FLAG_CLONEBOOT_BIT) >> 15) {
        s32 pm_res;
        while ((pm_res = PM_ForceToPowerOff()) == 4)
            OS_SpinWait(CARD_PULLOUT_POWER_DELAY_CYCLES);
        if (pm_res == 0)
            need_halt_pxi = 0;
    }
    if (need_halt_pxi)
        CARDi_SendPxiPullout(1, 1);
    OS_Terminate();
}
