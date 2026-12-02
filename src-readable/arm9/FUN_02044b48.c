// FUN_02044b48 - readable. matched: src/arm9/FUN_02044b48.c
/* Set bit bit_idx in the trigger signed mask byte when bit_idx < 4. */
#include <psz_model3d.h>

void ColliderTrigger_SetMaskBit(ColliderShape *trigger, s32 bit_idx)
{
    s32 bit_mask;

    if (bit_idx < COLLIDER_MASK_BIT_COUNT) {
        bit_mask = COLLIDER_MASK_BIT(bit_idx);
        COLLIDER_MASK_SET_AT(trigger, bit_mask);
    }
}
