// FUN_02044570 - readable. matched: src/arm9/FUN_02044570.c
/* Enable or disable collider slot col_idx, releasing its collision handle when disabled. */
#include <psz_model3d.h>

void ColliderList_SetSlotEnabled(ModelPartOwner *owner, s32 col_idx, s32 enabled)
{
    ColliderSlot *slot = &owner->colliders[col_idx];

    if (enabled)
        slot->flags |= COLLIDER_SLOT_FLAG_ENABLED;
    else {
        slot->flags &= ~COLLIDER_SLOT_FLAG_ENABLED;
        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), slot->handle);
        slot->handle = COLLIDER_HANDLE_INVALID;
    }
}
