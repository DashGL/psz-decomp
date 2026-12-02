// FUN_0203510c - readable. matched: src/arm9/FUN_0203510c.c
/* Set the active flag bit on collider slot_idx when within [0, 11). */
#include <psz_stage_col.h>

void ColliderMgr_EnableSlot(ColliderMgr *col_mgr, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < COLLIDER_SLOT_COUNT)
        col_mgr->entries[slot_idx].flags |= COLLIDER_FLAG_ACTIVE;
}
