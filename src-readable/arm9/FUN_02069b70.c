// FUN_02069b70 - readable. matched: src/arm9/FUN_02069b70.c
/* Allocate a free SND command slot, optionally flushing and blocking for ARM7 replies when the pool is empty. */
#include "psz_arm_tail_v1.h"

At1SndCommand *SND_AllocCommand(u32 flags)
{
    At1SndCommand *cmd;
    int block_mode;

    if (!SNDi_IsCommandAvailable())
        return 0;
    cmd = SNDi_PopFreeCommand();
    if (cmd)
        return cmd;
    if ((flags & 1) == 0)
        return 0;
    if (SNDi_GetPendingReplyCount() > 0) {
        block_mode = 0;
        do {
        } while (SND_RecvCommandReply(block_mode));
        cmd = SNDi_PopFreeCommand();
        if (cmd)
            return cmd;
    } else
        SND_FlushCommand(1);
    SNDi_RequestCommandProc();
    block_mode = 1;
    do {
        SND_RecvCommandReply(block_mode);
        cmd = SNDi_PopFreeCommand();
    } while (!cmd);
    return cmd;
}
