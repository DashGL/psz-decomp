// FUN_0205fef8 - readable. matched: src/arm9/FUN_0205fef8.c
/* Copy a connected child's MBUserInfo into the scratch buffer under IRQ lock and return it. */
#include "psz_nitro_arm_v3.h"

void *MB_CommGetChildUser(s32 child_aid)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (g_MbParentWork && MBi_IsValidAid(child_aid)) {
        MBParentWork *work = g_MbParentWork;
        MI_CpuCopy8(&work->user_info[child_aid - 1], &work->user_info_copy, MB_USER_INFO_SIZE);
        OS_RestoreInterrupts(prev_irq);
        return &g_MbParentWork->user_info_copy;
    }
    OS_RestoreInterrupts(prev_irq);
    return 0;
}
