// FUN_0206998c - readable. matched: src/arm9/FUN_0206998c.c
/* Initialize the ARM9 SND command pool, shared work buffer, and send the initial shared-work command to ARM7. */
#define AT1_SND_USE_FULL_WORK
#include "psz_arm_tail_v1.h"

void SND_CommandModuleInit(void)
{
    int idx;
    At1SndCommand *cmd;

    SNDi_InitSharedWorkQueue();
    g_SndCommandWork.free_head = &g_SndCommandWork.cmd_pool[0];
    for (idx = 0; idx < SND_CMD_POOL_LAST; idx++)
        g_SndCommandWork.cmd_pool[idx].next = &g_SndCommandWork.cmd_pool[idx + 1];
    g_SndCommandWork.cmd_pool[SND_CMD_POOL_LAST].next = 0;
    g_SndCommandWork.free_tail = &g_SndCommandWork.cmd_pool[SND_CMD_POOL_LAST];
    g_SndCommandWork.reserve_head = 0;
    g_SndCommandWork.reserve_tail = 0;
    g_SndCommandWork.sent_count = 0;
    g_SndCommandWork.waiting_tag = 0;
    g_SndCommandWork.sent_ring_idx = 0;
    g_SndCommandWork.next_tag = 1;
    g_SndCommandWork.free_count_or_pad = 0;
    g_SndSharedWorkPtr = AT1_INT(g_SndCommandWork.shared_work_buf);
    SNDi_InitSharedWorkBuf(g_SndCommandWork.shared_work_buf);
    cmd = SND_AllocCommand(1);
    if (cmd) {
        cmd->id = SND_CMD_ID_SET_SHARED_WORK;
        cmd->data0 = g_SndSharedWorkPtr;
        SND_PushCommand(cmd);
        SND_FlushCommand(1);
    }
}
