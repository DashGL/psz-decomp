// FUN_0205a45c - readable. matched: src/arm9/FUN_0205a45c.c
/* Change the default DMA channel used by the ROM archive, suspending it across the update. */
#include "psz_nitro_arm_v4.h"

u32 FS_SetDefaultDMA(u32 dma_channel)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 prev_channel = g_FsRomWork.dma_channel;
    s32 was_active = FS_SuspendArchive(g_FsRomArchive);
    g_FsRomWork.dma_channel = dma_channel;
    if (was_active)
        FS_ResumeArchive(g_FsRomArchive);
    OS_RestoreInterrupts(prev_irq);
    return prev_channel;
}
