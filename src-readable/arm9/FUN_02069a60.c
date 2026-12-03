// FUN_02069a60 - readable. matched: src/arm9/FUN_02069a60.c
/* Reclaim the next ARM7-completed sound command list onto the ARM9 free list, optionally blocking. */
#include "psz_nitro_arm_v5.h"

SNDCommand *SND_RecvCommandReply(u32 flags)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    SNDCommand *reply_head;
    SNDCommand *reply_tail;
    s32 ring_idx;
    if (flags & SND_COMMAND_BLOCK) {
        while (g_SndCmdFinishedTag == SND_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(prev_irq);
            OS_SpinWait(SND_REPLY_SPIN_CYCLES);
            prev_irq = OS_DisableInterrupts();
        }
    } else if (g_SndCmdFinishedTag == SND_GetFinishedCommandTag()) {
        OS_RestoreInterrupts(prev_irq);
        return 0;
    }
    ring_idx = N5_S32(g_SndCmdReadIndex);
    reply_head = g_SndCmdListRing[ring_idx];
    g_SndCmdReadIndex = N5_U32(ring_idx + 1);
    if (N5_S32(g_SndCmdReadIndex) > SND_CMD_LIST_RING_MAX)
        g_SndCmdReadIndex = 0;
    reply_tail = reply_head;
    while (reply_tail->next)
        reply_tail = reply_tail->next;
    if (g_SndCmdFreeTail)
        SND_CMD_PTR(g_SndCmdFreeTail)->next = reply_head;
    else
        g_SndCmdFreeHead = N5_U32(reply_head);
    g_SndCmdFreeTail = N5_U32(reply_tail);
    g_SndCmdPendingCount--;
    g_SndCmdFinishedTag++;
    OS_RestoreInterrupts(prev_irq);
    return reply_head;
}
