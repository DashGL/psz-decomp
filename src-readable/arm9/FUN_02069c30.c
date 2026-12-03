// FUN_02069c30 - readable. matched: src/arm9/FUN_02069c30.c
/* Flush the reserved SND command list to ARM7 over PXI, blocking when requested if the 8-slot queue is full. */
#include "psz_arm_tail_v1.h"

u32 SND_FlushCommand(u32 flags)
{
    u32 irq_state = AT1_OS_DisableInterrupts();

    if (!g_SndCommandWork.reserve_head) {
        AT1_OS_RestoreInterrupts(irq_state);
        return 1;
    }
    if (g_SndCommandWork.sent_count >= SND_CMD_QUEUE_LIMIT) {
        if (!(flags & 1)) {
            AT1_OS_RestoreInterrupts(irq_state);
            return 0;
        }
        AT1_SND_WAIT_QUEUE_ROOM();
        if (!g_SndCommandWork.reserve_head) {
            AT1_OS_RestoreInterrupts(irq_state);
            return 1;
        }
    }
    AT1_DC_FlushRange(g_SndCmdPoolBytes, SND_CMD_POOL_BYTES);
    if (PXI_SendWordByFifo(PXI_FIFO_TAG_SND, g_SndCommandWork.reserve_head, 0) < 0) {
        if (!(flags & 1)) {
            AT1_OS_RestoreInterrupts(irq_state);
            return 0;
        }
        while (g_SndCommandWork.sent_count >= SND_CMD_QUEUE_LIMIT ||
               PXI_SendWordByFifo(PXI_FIFO_TAG_SND, g_SndCommandWork.reserve_head, 0) < 0) {
            AT1_OS_RestoreInterrupts(irq_state);
            SND_RecvCommandReply(0);
            irq_state = AT1_OS_DisableInterrupts();
            AT1_DC_FlushRange(g_SndCmdPoolBytes, SND_CMD_POOL_BYTES);
            if (!g_SndCommandWork.reserve_head) {
                AT1_OS_RestoreInterrupts(irq_state);
                return 1;
            }
        }
    }
    g_SndSentRing[g_SndCommandWork.sent_ring_idx] = g_SndCommandWork.reserve_head;
    if (++g_SndCommandWork.sent_ring_idx > SND_CMD_QUEUE_LIMIT)
        g_SndCommandWork.sent_ring_idx = 0;
    g_SndCommandWork.reserve_head = 0;
    g_SndCommandWork.reserve_tail = 0;
    g_SndCommandWork.sent_count++;
    g_SndCommandWork.next_tag++;
    AT1_OS_RestoreInterrupts(irq_state);
    if (flags & 2)
        SNDi_RequestCommandProc();
    return 1;
}
