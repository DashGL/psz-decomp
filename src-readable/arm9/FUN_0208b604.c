// FUN_0208b604 - readable. matched: src/arm9/FUN_0208b604.c
/* Map an item category and subtype pair to its UI icon sprite ID, or -1 if unsupported. */
#include <psz_ui_v4.h>

s32 ItemClass_GetIconId(void *ctx, const u8 *item_desc)
{
    switch (item_desc[0]) {
    case 0: {
        s32 subtype = item_desc[1];

        if (subtype < 1)
            return ITEM_ICON_WEAPON_MELEE;
        if (subtype <= 7)
            return ITEM_ICON_WEAPON_MELEE;
        if (subtype <= 0xd)
            return ITEM_ICON_WEAPON_RANGED;
        if (subtype <= 0x10)
            return ITEM_ICON_WEAPON_FORCE;
        if (subtype == 0x11)
            return ITEM_ICON_MAG;
        return ITEM_ICON_WEAPON_MELEE;
    }
    case 1:
        return ITEM_ICON_ARMOR;
    case 2:
        return ITEM_ICON_UNIT;
    case 3:
        if (item_desc[1] == 0)
            return ITEM_ICON_CONSUMABLE_A;
        return ITEM_ICON_CONSUMABLE_B;
    case 4:
        return ITEM_ICON_MATERIAL;
    default:
        return ITEM_ICON_NONE;
    }
}
