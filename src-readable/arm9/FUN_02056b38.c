// FUN_02056b38 - readable. matched: src/arm9/FUN_02056b38.c
/* Main loop for the Game Card background worker thread: sleep until ready, then dispatch task. */
#include "psz_nitro_arm_v3.h"

void CARDi_TaskThread(void)
{
    void *null_queue = 0;
    CardCommon *card_work = &g_CardCommon;
    for (;;) {
        OSIntrMode prev_irq = OS_DisableInterrupts();
        while (!(card_work->stat_flags & CARD_STAT_TASK_READY))
            OS_SleepThread(null_queue);
        OS_RestoreInterrupts(prev_irq);
        card_work->task_func(card_work);
    }
}
