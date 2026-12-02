// FUN_020872c4 - readable. matched: src/arm9/FUN_020872c4.c
/* Return 1 when the save manager's I/O state is in the active busy range [1..5]. */
#include <psz_gameplay_v4.h>

u32 SaveMgr_IsBusy(SaveMgr *mgr)
{
    s32 cur_state = mgr->io_state;

    return GP4_SELECT_BOOL(cur_state >= SAVE_IO_STATE_BUSY_MIN && cur_state <= SAVE_IO_STATE_BUSY_MAX);
}
