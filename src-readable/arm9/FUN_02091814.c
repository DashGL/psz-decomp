// FUN_02091814 - readable. matched: src/arm9/FUN_02091814.c
/* Map an item category and subtype pair to its 2D UI icon sprite ID, or -1 if unknown. */
#include <psz_msg_ui.h>

int UiItem_GetIconSpriteId(const UiItemKindDesc *item_desc)
{
    switch (item_desc->category) {
    case 0: {
        int weapon_sub = item_desc->subtype;

        if (weapon_sub < 1)
            return UI_ITEM_ICON_SWORD;
        if (weapon_sub <= 7)
            return UI_ITEM_ICON_SWORD;
        if (weapon_sub <= 13)
            return UI_ITEM_ICON_GUN;
        if (weapon_sub <= 16)
            return UI_ITEM_ICON_ROD;
        if (weapon_sub == 17)
            return UI_ITEM_ICON_MAG_WEAPON;
        return UI_ITEM_ICON_SWORD;
    }
    case 1:
        return UI_ITEM_ICON_ARMOR;
    case 2:
        return UI_ITEM_ICON_UNIT;
    case 3:
        if (item_desc->subtype == 0)
            return UI_ITEM_ICON_MATE;
        return UI_ITEM_ICON_FLUID;
    case 4:
        return UI_ITEM_ICON_TECH_DISK;
    default:
        return UI_ITEM_ICON_INVALID;
    }
}
