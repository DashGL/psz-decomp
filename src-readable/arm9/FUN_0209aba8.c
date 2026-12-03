// FUN_0209aba8 - readable. matched: src/arm9/FUN_0209aba8.c
//
// Rolls an enemy or box drop record in priority order: special rare drop,
// three direct rare drops, secondary drop table 1, tiered common table 2,
// and finally the Meseta/consumable fallback entry.

#include "psz_arm9_final_c.h"

static inline int drop_roll_scaled(u32 rate, u32 mul)
{
    return FC_SELECT_BOOL(FC_DropRngMod(5000000) < rate * mul);
}

static inline int drop_roll_50k(u32 rate)
{
    return FC_SELECT_BOOL(FC_DropRngMod(50000) < rate);
}

#ifdef __cplusplus
extern "C" {
#endif

int DropTable_RollItem(FcDropRollerCtx *ctx, FcDropRecord *record, int special, void *out)
{
    if (!FC_SELECT_BOOL(record->enabled == 0)) {
        int multiplier = FC_StageGetDropMultiplier(FC_StageGetCurrentId());
        if (special) {
            u32 rate = record->special_rate;
            if (drop_roll_scaled(rate, multiplier)) {
                FC_DropCopyItem(out, &record->special_item);
                return 1;
            }
        }
        for (int idx = 0; idx < 3; idx++) {
            u32 rate = record->direct_rates[idx];
            if (drop_roll_scaled(rate, multiplier)) {
                FC_DropCopyItem(out, &record->direct_items[idx]);
                return 1;
            }
        }
        if (drop_roll_50k(record->table1_rate)) {
            FcDropTable1 *tbl1 = ctx->table1;
            if (tbl1->count <= record->table1_row)
                return 0;
            FcDropTable1Row *row = &tbl1->rows[record->table1_row];
            for (int idx = 0; idx < 5; idx++) {
                if (drop_roll_50k(row->rates[idx])) {
                    FC_DropCopyItem(out, &row->items[idx]);
                    return 1;
                }
            }
        } else if (drop_roll_50k(record->table2_rate)) {
            if (ctx->area_tier < 8) {
                int limit = (record->table2_rate > 50000) ? 9 : 255;
                u32 roll = FC_DropRngMod(50000);
                FcDropTable2 *tbl2 = ctx->table2;
                u16 *base = tbl2->thresholds;
                u16 *entry = base + tbl2->offsets[ctx->area_tier];
                for (int idx = 0; idx < limit; idx++, entry++) {
                    if (roll < *entry) {
                        FC_DropCopyItem(out, &tbl2->items[FC_U16_PTR_DIFF_IDX(entry, base)]);
                        return 1;
                    }
                }
            }
        }
        FC_DropRollMesetaFallback(out, record->fallback_a, record->fallback_b);
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
