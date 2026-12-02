// FUN_02069bf8 - readable. matched: src/arm9/FUN_02069bf8.c
/* Append a sound command node to the waiting command FIFO with interrupts disabled. */
#include <psz_nns_g3d.h>

void SND_EnqueueCommand(SndCommandNode *cmd)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();

    if (g_SndCmdQueue.waiting_tail == 0) {
        g_SndCmdQueue.waiting_head = cmd;
        g_SndCmdQueue.waiting_tail = cmd;
    } else {
        g_SndCmdQueue.waiting_tail->next = cmd;
        g_SndCmdQueue.waiting_tail = cmd;
    }
    cmd->next = 0;
    OS_RestoreInterrupts(saved_irq);
}
