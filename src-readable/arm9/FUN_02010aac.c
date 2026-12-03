// FUN_02010aac - readable. matched: src/arm9/FUN_02010aac.c
/* Pop the head stream load task from a task queue under interrupt lock and decrement owner count. */
#include <psz_sdk_arm_v2.h>

NnsV2SndStrmLoadTask *NNSi_SndArcStrmPopTask(NnsV2FndList *task_list)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    NnsV2SndStrmLoadTask *task = NNS_FndGetNextListObject(task_list, 0);

    if (task) {
        NnsV2SndArcStrmPlayer *strm_owner;
        NNS_FndRemoveListObject(task_list, task);
        strm_owner = task->owner;
        strm_owner->pending_tasks--;
    }
    OS_RestoreInterrupts(irq_state);
    return task;
}
