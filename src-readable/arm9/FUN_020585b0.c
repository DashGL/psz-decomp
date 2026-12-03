// FUN_020585b0 - readable. matched: src/arm9/FUN_020585b0.c
/* Unlink a completed FSFile command from its archive queue, store its result, and wake waiters. */
#include "psz_nitro_arm_v4.h"

void FSi_ReleaseCommand(FSFileDetail *file, s32 result)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    FSFileDetail *prev_node = file->link_prev;
    FSFileDetail *next_node = file->link_next;
    if (prev_node)
        prev_node->link_next = next_node;
    if (next_node)
        next_node->link_prev = prev_node;
    file->link_prev = 0;
    file->link_next = 0;
    file->stat &= ~FS_FILE_STAT_CMD_CLEAR_MASK;
    file->error = result;
    OS_WakeupThread(file->queue);
    OS_RestoreInterrupts(prev_irq);
}
