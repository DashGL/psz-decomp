// FUN_0204dbf0 - readable. matched: src/arm9/FUN_0204dbf0.c
/* Increase one of a weapon record's five packed attribute percentages, rolling randomly if negative. */
#include <psz_stage_v5.h>

s32 WeaponItem_BoostElementPctV5(s32 *item_rec, u32 attr_kind, s32 boost_amt)
{
    s32 updated = 0;

    if (WeaponItem_IsModifiableV5(item_rec)) {
        s32 cur_pct;
        if (boost_amt < 0) {
            u32 roll = StageRng_NextRangeV5(100);
            if (roll < 20)
                boost_amt = 15;
            else if (roll < 60)
                boost_amt = 10;
            else
                boost_amt = 5;
        }
        cur_pct = 0;
        FX_V5_GET_ELEM_VAL(item_rec, attr_kind, cur_pct);
        cur_pct += boost_amt;
        if (cur_pct > FX_V5_ELEM_MAX_PCT)
            cur_pct = FX_V5_ELEM_MAX_PCT;
        FX_V5_SET_ELEM_VAL(item_rec, attr_kind, cur_pct);
        item_rec[2] |= FX_V5_ELEM_FLAG_MODIFIED;
        updated = 1;
    }
    return updated;
}
