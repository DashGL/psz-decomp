// FUN_0209c160 - readable. matched: src/arm9/FUN_0209c160.c
/* Roll a weighted bonus drop ID and clamped quantity from the table's packed 3-bit drop weights. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 LootTable_RollBonusDrop(LootBonusTable *tbl, s32 *out_qty, s32 use_alt_chance)
{
    LootBonusChoiceList cand_list;
    s32 drop_cat = LootTable_GetCategory(tbl);
    u32 drop_rate;
    u32 roll_val;

    if (use_alt_chance)
        drop_rate = tbl->alt_chance[drop_cat];
    else
        drop_rate = tbl->base_chance[drop_cat];
    roll_val = LootRng_NextMod(LOOT_BONUS_PERCENT_MAX);
    {
        s32 max_qty = *out_qty;
        s32 out_id = 0;

        *out_qty = 1;
        if (roll_val < drop_rate) {
            s32 grp_idx;
            s32 base_off;

            roll_val = 0;
            base_off = 0;
            for (grp_idx = 0; grp_idx < LOOT_BONUS_GROUP_COUNT; grp_idx++) {
                s32 bit_idx = 0;
                u32 packed_bits = tbl->packed_weights[drop_cat][grp_idx];
                while (packed_bits) {
                    s32 bonus_w = packed_bits & 7;
                    if (bonus_w > 0) {
                        cand_list[roll_val].entry_idx = UIV7_TO_S16(bit_idx + base_off);
                        cand_list[roll_val].max_bonus = UIV7_TO_S16(bonus_w);
                        roll_val++;
                    }
                    bit_idx++;
                    packed_bits >>= 3;
                }
                base_off += LOOT_BONUS_GROUP_STRIDE;
            }
            if (roll_val) {
                roll_val = LootRng_NextMod(roll_val);
                *out_qty += LootRng_NextMod(cand_list[roll_val].max_bonus);
                out_id = cand_list[roll_val].entry_idx + 1;
                if (max_qty < *out_qty)
                    *out_qty = max_qty;
            }
        }
        return out_id;
    }
}

#ifdef __cplusplus
}
#endif
