// FUN_02035128 - readable. matched: src/arm9/FUN_02035128.c
/* Clear the active flag bit on collider slot_idx when within [0, 11). */
#include <psz_stage_col.h>

void ColliderMgr_DisableSlot(ColliderMgr *col_mgr, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < COLLIDER_SLOT_COUNT)
        col_mgr->entries[slot_idx].flags &= ~COLLIDER_FLAG_ACTIVE;
}
