// FUN_02087138 - readable. matched: src/arm9/FUN_02087138.c
/* Return 1 when the save manager holds a valid slot index (0..2) and its I/O state is idle. */
#include <psz_gameplay_v4.h>

s32 SaveSlot_IsReady(SaveMgr *mgr)
{
    if (mgr->active_slot >= 0 && mgr->active_slot < SAVE_SLOT_COUNT && !mgr->io_state)
        return 1;
    return 0;
}
