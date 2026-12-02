// FUN_02044630 - readable. matched: src/arm9/FUN_02044630.c
/* Update slot group flag and set the live collision group to 0 (active) or 7 (default). */
#include <psz_model3d.h>

void ColliderList_SetSlotGroup(ModelPartOwner *owner, s32 col_idx, s32 use_group0)
{
    ColliderSlot *slot = &owner->colliders[col_idx];
    s32 handle;
    ColliderGroupInfo info;

    if (use_group0)
        slot->flags |= COLLIDER_SLOT_FLAG_GROUP0;
    else
        slot->flags &= ~COLLIDER_SLOT_FLAG_GROUP0;
    handle = slot->handle;
    if (handle != COLLIDER_HANDLE_INVALID) {
        info = *ColliderMgr_GetGroupInfo(ColliderMgr_GetInstance(), handle);
        if (PSZ_M3D_ENUM_BOOL(slot->flags & COLLIDER_SLOT_FLAG_GROUP0))
            info.group = COLLIDER_GROUP_ACTIVE;
        else
            info.group = COLLIDER_GROUP_DEFAULT;
        ColliderMgr_SetGroupInfo(ColliderMgr_GetInstance(), handle, &info);
    }
}
