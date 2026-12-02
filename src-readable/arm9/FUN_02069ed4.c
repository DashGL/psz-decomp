// FUN_02069ed4 - readable. matched: src/arm9/FUN_02069ed4.c
/* Count the number of available nodes in the sound command free list. */
#include <psz_nns_g3d.h>

u32 SND_CountFreeCommand(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    u32 free_count = 0;
    SndCommandNode *cursor = g_SndCmdQueue.free_head;

    while (cursor) {
        cursor = cursor->next;
        free_count++;
    }
    OS_RestoreInterrupts(saved_irq);
    return free_count;
}
