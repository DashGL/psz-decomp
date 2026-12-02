// FUN_020825f8 - readable. matched: src/arm9/FUN_020825f8.c
/* Test a bitmask against one of four area layer read-flag bytes for a valid slot [0, 4). */
#include <psz_gameplay_v2.h>

int AreaLayerFlags_TestBit(AreaLayerFlags *layer_flags, s32 slot_idx, u32 bit_mask)
{
    if (slot_idx >= 0 && slot_idx < AREA_LAYER_SLOT_COUNT) {
        if (layer_flags->read_masks[slot_idx] & bit_mask)
            return 1;
        return 0;
    }
    return 0;
}
