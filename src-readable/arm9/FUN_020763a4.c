// FUN_020763a4 - readable. matched: src/arm9/FUN_020763a4.c
/* Set or clear a single bit in a stage object's bitmask word. */
#include <psz_action_ui.h>

void StageBitmaskObj_SetBit(StageBitmaskObj *obj, u32 bit_idx, int enable)
{
    u32 updated_mask;

    if (enable)
        updated_mask = obj->mask_bits | (1u << bit_idx);
    else
        updated_mask = obj->mask_bits & ~(1u << bit_idx);
    obj->mask_bits = updated_mask;
}
