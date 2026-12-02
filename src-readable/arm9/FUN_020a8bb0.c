// FUN_020a8bb0 - readable. matched: src/arm9/FUN_020a8bb0.c
/* Extract an item's elemental category from its flag bits, falling back to its subtype classification table. */
#include <psz_ui_v5.h>

s32 ItemData_GetElementCategory(const ItemRecord12 *item)
{
    s32 elem_cat = (item->flag_word & ITEM_ELEM_MASK) >> ITEM_ELEM_SHIFT;

    if (!elem_cat) {
        ItemKey4 item_key = item->key;
        switch (item_key.subtype) {
        case 0:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        default:
            elem_cat = 0;
            break;
        case 1:
        case 7:
        case 9:
        case 16:
        case 19:
        case 22:
            elem_cat = 1;
            break;
        case 2:
        case 8:
        case 10:
        case 13:
        case 20:
        case 23:
            elem_cat = 3;
            break;
        case 3:
        case 5:
        case 11:
        case 14:
        case 17:
        case 24:
            elem_cat = 2;
            break;
        case 4:
        case 6:
        case 12:
        case 15:
        case 18:
        case 21:
            elem_cat = 4;
            break;
        }
    }
    return elem_cat;
}
