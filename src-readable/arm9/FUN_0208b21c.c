// FUN_0208b21c - readable. matched: src/arm9/FUN_0208b21c.c
/* Check whether an item filter record permits equipping an item of the given category and group. */
#include <psz_ui_v4.h>

s32 ItemClass_CanEquipInCategory(const ItemFilterRecord *filter_rec, s32 item_group, s32 equip_cat)
{
    switch (equip_cat) {
    case 2:
    case 4:
        return 0;
    case 5:
    case 6:
        return 1;
    case 0:
    case 1:
        if (Ui_ItemTierFromFlags(filter_rec->flags) > ITEM_CLASS_MAX_TIER)
            return 0;
        if (Ui_InRangeU32(item_group, 7, 1u))
            return 1;
        break;
    case 3:
        if (Ui_ItemTierFromFlags(filter_rec->flags) > ITEM_CLASS_MAX_TIER)
            return 0;
        if (Ui_InRangeU32(item_group, 9, 1u))
            return 1;
        break;
    }
    switch (item_group) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
        return 1;
    default:
        return 0;
    }
}
