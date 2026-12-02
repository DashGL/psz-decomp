// FUN_0208b670 - readable. matched: src/arm9/FUN_0208b670.c
/* Resolve the equip badge icon ID for a weapon subtype or armor item descriptor. */
#include <psz_ui_v4.h>

s32 ItemClass_GetWeaponArmorBadge(void *ctx, const u8 *item_desc)
{
    if (ItemClass_MatchCategory(item_desc, 0)) {
        s32 subtype = item_desc[1];

        if (subtype <= 7)
            return ITEM_BADGE_MELEE;
        if (subtype <= 13)
            return ITEM_BADGE_RANGED;
        if (subtype <= 16)
            return ITEM_BADGE_FORCE;
    }
    if (ItemClass_MatchCategory(item_desc, 1))
        return ITEM_BADGE_ARMOR;
    return ITEM_ICON_NONE;
}
