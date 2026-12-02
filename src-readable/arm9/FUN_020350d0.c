// FUN_020350d0 - readable. matched: src/arm9/FUN_020350d0.c
/* Bind a collider descriptor into the first available slot [0, 11), mark it active, and return its index or -1. */
#include <psz_stage_col.h>

int ColliderMgr_Register(ColliderMgr *col_mgr, void *col_desc)
{
    int slot_idx;
    for (slot_idx = 0; slot_idx < COLLIDER_SLOT_COUNT; slot_idx++) {
        if (ColliderEntry_TryBind(&col_mgr->entries[slot_idx], col_desc)) {
            col_mgr->entries[slot_idx].flags |= COLLIDER_FLAG_ACTIVE;
            return slot_idx;
        }
    }
    return -1;
}
