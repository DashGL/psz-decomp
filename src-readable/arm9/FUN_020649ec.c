// FUN_020649ec - readable. matched: src/arm9/FUN_020649ec.c
/* Queue the Multiboot task-thread shutdown task under interrupt lock when available. */
#include "psz_nitro_arm_v3.h"

void MBi_EndTaskThread(s32 callback_arg)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    if (MBi_IsTaskAvailable())
        MBi_SetTask(&g_MbTaskWorkD->end_task, 0, callback_arg, 0);
    OS_RestoreInterrupts(prev_irq);
}
