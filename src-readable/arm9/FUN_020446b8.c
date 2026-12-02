// FUN_020446b8 - readable. matched: src/arm9/FUN_020446b8.c
/* Clear the owner collider-enabled flag and release all live collider slot handles. */
#include <psz_model3d.h>

void ColliderList_DisableAll(ModelPartOwner *owner)
{
    s32 col_idx;

    owner->vis_flags &= ~MODEL_OWNER_FLAG_COLLIDERS_ON;
    for (col_idx = 0; col_idx < owner->collider_count; col_idx++) {
        ColliderSlot *slot = &owner->colliders[col_idx];

        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), slot->handle);
        slot->handle = COLLIDER_HANDLE_INVALID;
    }
}
