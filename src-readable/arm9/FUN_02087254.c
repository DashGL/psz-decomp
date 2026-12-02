// FUN_02087254 - readable. matched: src/arm9/FUN_02087254.c
/* Query heap stats and initiate an asynchronous save-slot read operation. */
#include <psz_gameplay_v4.h>

s32 SaveMgr_StartSlotRead(SaveMgr *mgr)
{
    u32 free_bytes = 0;
    u32 max_block = 0;

    Gp4_HeapGetStats(&free_bytes, &max_block, 0, 0);
    if (Gp4_SaveMgrBeginReadOp(mgr, SAVE_IO_CMD_READ)) {
        mgr->io_state = SAVE_IO_STATE_READ;
        mgr->io_mode = 0;
        return 1;
    }
    return 0;
}
