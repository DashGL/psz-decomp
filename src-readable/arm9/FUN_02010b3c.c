// FUN_02010b3c - readable. matched: src/arm9/FUN_02010b3c.c
/* Return an archive stream load task to the global free list under interrupt lock. */
#include <psz_sdk_arm_v2.h>

OSIntrMode NNSi_SndArcStrmFreeTask(void *task)
{
    OSIntrMode irq_state = OS_DisableInterrupts();

    NNS_FndAppendListObject(&g_NnsSndStrmFreeTaskList, task);
    return OS_RestoreInterrupts(irq_state);
}
