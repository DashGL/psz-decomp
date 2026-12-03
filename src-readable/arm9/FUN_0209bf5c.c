// FUN_0209bf5c - readable. matched: src/arm9/FUN_0209bf5c.c
/* Initialize a rolled item's base parameters, clear its attribute percents, and roll tier-dependent percent and element. */
#include "psz_game_v8.h"

void ItemGen_RollAttributes(void *unused_ctx, G8RollableItem *item)
{
    int base_tier = item->roll_tier;
    int roll_kind = G8_VOL_LOAD_U8(item->roll_tier);
    if (G8Item_InitBaseParams(item, base_tier, -1)) {
        item->attr_lo.bf.native_pct = 0;
        item->attr_lo.bf.beast_pct = 0;
        item->attr_lo.bf.machine_pct = 0;
        item->attr_hi.bf.dark_pct = 0;
        item->attr_lo.bf.hit_pct = 0;
        item->attr_hi.bf.element = 0;
        if (roll_kind < 1) {
            item->attr_lo.bf.hit_pct = G8_ATTR_HIT_DEFAULT;
            return;
        }
        if (roll_kind < 5) {
            int pct_val = G8Rand_NextRange(G8_ATTR_PCT_RAND_RANGE) + G8_ATTR_PCT_BASE;
            switch (roll_kind) {
            case 1:
                item->attr_lo.raw = (item->attr_lo.raw & G8_ATTR_SLOT_NATIVE_MASK) | (G8_AS_U32(pct_val) << 18);
                break;
            case 2:
                item->attr_lo.raw = (item->attr_lo.raw & G8_ATTR_SLOT_BEAST_MASK) | (G8_AS_U32(pct_val) << 11);
                break;
            case 3:
                item->attr_lo.raw = (item->attr_lo.raw & G8_ATTR_SLOT_MACHINE_MASK) | (G8_AS_U32(pct_val) << 4);
                break;
            case 4:
                item->attr_hi.raw = (item->attr_hi.raw & G8_ATTR_SLOT_DARK_MASK) | (G8_AS_U32(pct_val) << 24);
                break;
            }
            {
                int elem_id = G8Rand_NextRange(G8_ELEM_RAND_RANGE) + 1;
                item->attr_hi.raw = (item->attr_hi.raw & ~G8_ATTR_ELEM_MASK) | (G8_AS_U32(elem_id) << 2);
            }
        }
    }
}
