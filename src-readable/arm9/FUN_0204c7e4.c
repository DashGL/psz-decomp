// FUN_0204c7e4 - readable. matched: src/arm9/FUN_0204c7e4.c
/* Classify a battle item key by subtype into category 2 (melee), 0 (tech), or 9 (default). */
#include <psz_stage_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 BattleItem_GetCategory(const BattleItemKeyCpp *item_key)
{
    s32 category = ITEM_CAT_DEFAULT;
    if (StageExt_ItemMatchesSubtype(*item_key, 2) || StageExt_ItemMatchesSubtype(*item_key, 6) ||
        StageExt_ItemMatchesSubtype(*item_key, 10) || StageExt_ItemMatchesSubtype(*item_key, 17) ||
        StageExt_ItemMatchesSubtype(*item_key, 18) || StageExt_ItemMatchesSubtype(*item_key, 20) ||
        StageExt_ItemMatchesSubtype(*item_key, 28) || StageExt_ItemMatchesSubtype(*item_key, 29) ||
        StageExt_ItemMatchesSubtype(*item_key, 30))
        category = ITEM_CAT_MELEE;
    else if (StageExt_ItemMatchesSubtype(*item_key, 4) || StageExt_ItemMatchesSubtype(*item_key, 8) ||
             StageExt_ItemMatchesSubtype(*item_key, 21) || StageExt_ItemMatchesSubtype(*item_key, 12) ||
             StageExt_ItemMatchesSubtype(*item_key, 23) || StageExt_ItemMatchesSubtype(*item_key, 24))
        category = ITEM_CAT_TECH;
    return category;
}

#ifdef __cplusplus
}
#endif
