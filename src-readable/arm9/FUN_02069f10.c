// FUN_02069f10 - readable. matched: src/arm9/FUN_02069f10.c
/* Count the number of queued nodes in the sound waiting command list. */
#include <psz_nns_g3d.h>

u32 SND_CountWaitingCommand(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    u32 wait_count = 0;
    SndCommandNode *cursor = g_SndCmdQueue.waiting_head;

    while (cursor) {
        cursor = cursor->next;
        wait_count++;
    }
    OS_RestoreInterrupts(saved_irq);
    return wait_count;
}
