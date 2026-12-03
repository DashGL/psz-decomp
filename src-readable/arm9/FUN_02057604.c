// FUN_02057604 - readable. matched: src/arm9/FUN_02057604.c
/* Notify ARM7 of cartridge pull-out termination over PXI and halt the ARM9 CPU. */
#include "psz_nitro_arm_v3.h"

void CTRDG_TerminateForPulledOut(void)
{
    CTRDGi_SendtoPxi(CTRDG_PXI_CMD_TERMINATE);
    OS_Terminate();
}
