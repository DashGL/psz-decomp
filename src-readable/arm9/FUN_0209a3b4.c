// FUN_0209a3b4 - readable. matched: src/arm9/FUN_0209a3b4.c
/* Test whether the signed slot bitmask at +0xcc has the bit set for slot index below 4. */
#include <psz_net_ext.h>

s32 FieldGauge_HasSlotBit(FieldGaugeState *gauge, s32 slot_idx)
{
    if (slot_idx < FIELD_GAUGE_SLOT_LIMIT) {
        s8 slot_bit = NET_EXT_BIT_MASK_S8(slot_idx);

        if (gauge->slot_mask & slot_bit)
            return 1;
        return 0;
    }
    return 0;
}
