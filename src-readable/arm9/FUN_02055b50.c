// FUN_02055b50 - readable. matched: src/arm9/FUN_02055b50.c
/* Sleep until the active asynchronous CARD operation finishes and return whether it succeeded. */
#include "psz_nitro_arm_v4.h"

s32 CARDi_WaitAsync(void)
{
    CardCommonWork *work = &g_CardCommon;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    while (work->flag & CARD_STAT_BUSY)
        OS_SleepThread(work->busy_queue);
    OS_RestoreInterrupts(prev_irq);
    return *work->result_ptr == 0;
}
