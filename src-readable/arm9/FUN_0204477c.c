// FUN_0204477c - readable. matched: src/arm9/FUN_0204477c.c
/* Store param_a and param_b on collider slot col_idx when within bounds. */
#include <psz_model3d.h>

void ColliderList_SetSlotParams(ModelPartOwner *owner, s32 col_idx, u32 extent_a, u32 extent_b)
{
    if (col_idx >= 0 && col_idx < owner->collider_count) {
        owner->colliders[col_idx].extent_a = extent_a;
        owner->colliders[col_idx].extent_b = extent_b;
    }
}
