// FUN_020445a8 - readable. matched: src/arm9/FUN_020445a8.c
/* Update slot active flag and mirror bit 0 into the live collision record when bound. */
#include <psz_model3d.h>

void ColliderList_SetSlotActive(ModelPartOwner *owner, s32 col_idx, s32 active)
{
    ColliderSlot *slot = &owner->colliders[col_idx];
    s32 handle;
    ColliderRecord rec;

    if (active)
        slot->flags |= COLLIDER_SLOT_FLAG_ACTIVE;
    else
        slot->flags &= ~COLLIDER_SLOT_FLAG_ACTIVE;
    handle = slot->handle;
    if (handle != COLLIDER_HANDLE_INVALID) {
        rec = *ColliderMgr_GetRecord(ColliderMgr_GetInstance(), handle, 0);
        if (PSZ_M3D_ENUM_BOOL(slot->flags & COLLIDER_SLOT_FLAG_ACTIVE))
            rec.flags |= COLLIDER_REC_FLAG_ACTIVE;
        else
            rec.flags &= ~COLLIDER_REC_FLAG_ACTIVE;
        ColliderMgr_SetRecord(ColliderMgr_GetInstance(), handle, 0, &rec);
    }
}
