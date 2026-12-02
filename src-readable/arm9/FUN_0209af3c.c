// FUN_0209af3c - readable. matched: src/arm9/FUN_0209af3c.c
/* Return the event count for slot [0..1] when WorldEventMgr is ready, else 0. */
#include <psz_world_fx.h>

u32 WorldEventMgr_GetSlotCount(s32 slot_idx)
{
    if (WorldEventMgr_IsReady() && slot_idx >= 0 && slot_idx < WORLD_EVENT_SLOT_COUNT) {
        WorldEventMgr *evt_mgr = g_WorldEventMgr;

        return evt_mgr->slot_counts[slot_idx];
    }
    return 0;
}
