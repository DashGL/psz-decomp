// FUN_02067484 - readable. matched: src/arm9/FUN_02067484.c
/* Initialize all core NitroSDK OS, PXI, MI, IRQ, thread, CTRDG, CARD, and PM subsystems. */
#include "psz_nitro_arm_v4.h"

void OS_Init(void)
{
    OS_InitArena();
    PXI_Init();
    OS_InitLock();
    OS_InitArenaEx();
    OSi_InitIrqQueue();
    OS_SetIrqStackChecker();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
    OSi_InitPrevPanic();
}
