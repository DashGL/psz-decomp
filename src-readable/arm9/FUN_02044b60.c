// FUN_02044b60 - readable. matched: src/arm9/FUN_02044b60.c
/* Return 1 when bit bit_idx is set in the trigger signed mask byte and bit_idx < 4. */
#include <psz_model3d.h>

s32 ColliderTrigger_HasMaskBit(ColliderShape *trigger, s32 bit_idx)
{
    if (bit_idx < COLLIDER_MASK_BIT_COUNT) {
        s8 bit_mask = COLLIDER_MASK_BIT(bit_idx);

        if (trigger->mask_bits & bit_mask)
            return 1;
        return 0;
    }
    return 0;
}
