// FUN_0204475c - readable. matched: src/arm9/FUN_0204475c.c
/* Return a pointer to collider slot col_idx, or NULL if col_idx is out of bounds. */
#include <psz_model3d.h>

ColliderSlot *ColliderList_GetSlot(ModelPartOwner *owner, s32 col_idx)
{
    if (col_idx < 0 || col_idx >= owner->collider_count)
        return 0;
    return &owner->colliders[col_idx];
}
