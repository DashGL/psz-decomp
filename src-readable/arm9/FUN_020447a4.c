// FUN_020447a4 - readable. matched: src/arm9/FUN_020447a4.c
/* Enable override mode and store override parameters on collider slot col_idx. */
#include <psz_model3d.h>

void ColliderList_SetSlotOverride(ModelPartOwner *owner, s32 col_idx, u32 val_a, u32 val_b, u16 val_short)
{
    if (col_idx >= 0 && col_idx < owner->collider_count) {
        ColliderSlot *slot = &owner->colliders[col_idx];

        slot->override_active = 1;
        slot->override_a = val_a;
        slot->override_b = val_b;
        slot->override_val = val_short;
    }
}
