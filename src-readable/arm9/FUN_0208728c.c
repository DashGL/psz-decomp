// FUN_0208728c - readable. matched: src/arm9/FUN_0208728c.c
/* Query heap stats and initiate an asynchronous save-slot write operation. */
#include <psz_gameplay_v4.h>

s32 SaveMgr_StartSlotWrite(SaveMgr *mgr)
{
    u32 free_bytes = 0;
    u32 max_block = 0;

    Gp4_HeapGetStats(&free_bytes, &max_block, 0, 0);
    if (Gp4_SaveMgrBeginWriteOp(mgr, SAVE_IO_CMD_WRITE)) {
        mgr->io_state = SAVE_IO_STATE_WRITE;
        mgr->io_mode = 1;
        return 1;
    }
    return 0;
}
