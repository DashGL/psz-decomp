// FUN_020b6610 - readable. matched: src/arm9/FUN_020b6610.c
/* Compute a weapon's base attack or technique stat from its metadata or randomized limit table. */
#include "psz_arm9_final_d.h"

#pragma always_inline on
static inline FdWeaponCatBool is_tech_category(int category)
{
    FdWeaponCatBool matched = FD_WCAT_FALSE;
    if (category >= 14 && category <= 16)
        matched = FD_WCAT_TRUE;
    return matched;
}

static inline FdWeaponCatBool is_melee_category(int category)
{
    return (category >= 1 && category <= 7) ? FD_WCAT_TRUE : FD_WCAT_FALSE;
}

static inline FdWeaponCatBool is_gun_category(int category)
{
    return (category >= 8 && category <= 13) ? FD_WCAT_TRUE : FD_WCAT_FALSE;
}

extern "C" int FdStat_CalcWeaponBaseStat(FdStatSubObj *stat, FdItemKey *item, int randomize)
{
    int stat_val = 0;

    if (FdItem_HasTrait(item, 0)) {
        u8 category = item->bytes[1];
        if (is_tech_category(category)) {
            if (randomize) {
                s16 limits[12];
                FdItemKey key_copy = *item;
                if (FdItemDB_GetWeaponLimits(stat->owner_id, &key_copy, limits)) {
                    int low = limits[0];
                    int range = limits[1] - low;
                    if (range >= 0)
                        stat_val = low + FdRng_NextRange(range);
                }
            } else {
                FdItemKey key_copy = *item;
                FdWeaponMeta *meta = FdItemDB_GetWeaponMeta(&key_copy);
                if (meta)
                    stat_val = meta->base_stat;
            }
        } else if (is_melee_category(category) || is_gun_category(category)) {
            FdItemKey key_copy = *item;
            FdWeaponMeta *meta = FdItemDB_GetWeaponMeta(&key_copy);
            if (meta) {
                int sub_kind = meta->sub_kind;
                if (sub_kind == 5)
                    stat_val = FdItemDB_GetSubKindStat(sub_kind, meta->param_index);
            }
        }
    }
    return stat_val;
}
