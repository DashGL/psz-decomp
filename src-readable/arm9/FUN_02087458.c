// FUN_02087458 - readable. matched: src/arm9/FUN_02087458.c
/* Reset the save manager's active slot state and zero-initialize its 3444-byte work buffer. */
#include <psz_gameplay_v4.h>

void SaveMgr_ResetWorkSlot(SaveMgr *mgr)
{
    mgr->io_state = SAVE_IO_STATE_IDLE;
    mgr->active_slot = SAVE_SLOT_INDEX_NONE;
    GP4_FILL_FAST_ZERO(&mgr->summary, SAVE_WORK_DATA_BYTES);
    Gp4_SaveWorkDataClear(&mgr->summary);
}
