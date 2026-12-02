// FUN_02046724 - readable. matched: src/arm9/FUN_02046724.c
/* Look up a weapon's tier parameter block from its 4-byte item key and copy it to the output buffer. */
#include <psz_stage_v5.h>

s32 WeaponParam_LookupTierEntryV5(u32 *out_entry, u32 unused_ctx, WeaponKey4V5 *item_key, s32 alt_flag)
{
    WeaponKey4V5 tier_key;
    WeaponKey4V5 cat_key;
    WeaponKey4V5 sub_key;
    s32 matched = 0;
    s32 tier_idx;
    u8 weapon_type = item_key->bytes[1];

    cat_key = *item_key;
    if (ItemKey_HasCategoryV5(&cat_key, 0) && weapon_type != WEAPON_TYPE_MAG) {
        tier_idx = 0;
        sub_key = *item_key;
        if (!ItemKey_HasSubTypeV5(&sub_key, 0)) {
            tier_key = *item_key;
            tier_idx = ItemKey_GetTierIndexV5(&tier_key);
        }
        if (tier_idx >= 0 && tier_idx < WEAPON_TIER_COUNT) {
            char *group_base = g_WeaponParamTableV5 + WEAPON_GROUP_STRIDE * weapon_type;
            WeaponParam_CopyEntryV5(out_entry, group_base + WEAPON_ENTRY_STRIDE * tier_idx);
            if (weapon_type == WEAPON_TYPE_SLICER_ALT && alt_flag)
                out_entry[1] += 1;
            if (weapon_type == WEAPON_TYPE_ROD && tier_idx == 3)
                WeaponParam_CopyEntryV5(out_entry, group_base);
            matched = 1;
        }
    }
    return matched;
}
