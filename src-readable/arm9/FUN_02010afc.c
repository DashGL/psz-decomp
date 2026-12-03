// FUN_02010afc - readable. matched: src/arm9/FUN_02010afc.c
/* Pop a free archive stream load task from the global free list under interrupt lock. */
#include <psz_sdk_arm_v2.h>

void *NNSi_SndArcStrmAllocTask(void)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    void *task = NNS_FndGetNextListObject(&g_NnsSndStrmFreeTaskList, 0);

    if (task)
        NNS_FndRemoveListObject(&g_NnsSndStrmFreeTaskList, task);
    OS_RestoreInterrupts(irq_state);
    return task;
}
