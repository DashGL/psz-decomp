// FUN_02082614 - readable. matched: src/arm9/FUN_02082614.c
/* Set bitmask bits in one of four area layer write-flag bytes for a valid slot [0, 4). */
#include <psz_gameplay_v2.h>

void AreaLayerFlags_SetBit(AreaLayerFlags *layer_flags, s32 slot_idx, u32 bit_mask)
{
    if (slot_idx >= 0 && slot_idx < AREA_LAYER_SLOT_COUNT)
        layer_flags->write_masks[slot_idx] |= bit_mask;
}
