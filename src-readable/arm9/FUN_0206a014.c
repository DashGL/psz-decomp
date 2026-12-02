// FUN_0206a014 - readable. matched: src/arm9/FUN_0206a014.c
/* Pop and return the head node from the sound command free list with interrupts disabled. */
#include <psz_nns_g3d.h>

SndCommandNode *SND_PopFreeCommand(void)
{
    OSIntrMode saved_irq = OS_DisableInterrupts();
    SndCommandNode *first_node = g_SndCmdQueue.free_head;
    SndCommandNode *next_node;

    if (!first_node) {
        OS_RestoreInterrupts(saved_irq);
        return 0;
    }
    next_node = first_node->next;
    g_SndCmdQueue.free_head = next_node;
    if (!next_node)
        g_SndCmdQueue.free_tail = 0;
    OS_RestoreInterrupts(saved_irq);
    return first_node;
}
