// FUN_02010a3c - readable. matched: src/arm9/FUN_02010a3c.c
/* Remove and free all pending stream load tasks belonging to the given stream player under IRQ lock. */
#include <psz_sdk_arm.h>

void NNSi_SndArcStrmRemoveLoadTask(NnsFndList *task_list, NnsSndArcStrmPlayer *target_player)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    NnsSndArcStrmTask *cur_task = NNS_FndGetNextListObject(task_list, 0);

    while (cur_task) {
        NnsSndArcStrmTask *next_task = NNS_FndGetNextListObject(task_list, cur_task);
        if (cur_task->player == target_player) {
            NNS_FndRemoveListObject(task_list, cur_task);
            NNSi_SndArcStrmFreeTask(cur_task);
        }
        cur_task = next_task;
    }
    OS_RestoreInterrupts(saved_irq);
}
