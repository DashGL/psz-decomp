// FUN_02044820 - readable. matched: src/arm9/FUN_02044820.c
/* Find the slot index matching target_handle, or return -1 when not found. */
#include <psz_model3d.h>

s32 ColliderList_FindByHandle(ModelPartOwner *owner, s32 target_handle)
{
    if (target_handle != COLLIDER_HANDLE_INVALID) {
        s32 total = owner->collider_count;
        s32 col_idx;

        for (col_idx = 0; col_idx < total; col_idx++) {
            s32 cur_handle = owner->colliders[col_idx].handle;

            if (cur_handle == target_handle)
                return col_idx;
        }
    }
    return COLLIDER_HANDLE_INVALID;
}
