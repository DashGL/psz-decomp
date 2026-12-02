// FUN_0208b0b4 - readable. matched: src/arm9/FUN_0208b0b4.c
/* Classify an item record's subtype byte into one of eight high-level equipment category buckets. */
#include <psz_ui_v4.h>

s32 ItemClass_ClassifyEquipGroup(void *ctx, const u8 *item_data)
{
    switch ((item_data + ItemClass_GetHeaderOffset(ctx, item_data))[2]) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return ITEM_CLASS_EQUIP_WEAPON;
    case 41:
    case 42:
    case 43:
        return ITEM_CLASS_EQUIP_ARMOR;
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        return ITEM_CLASS_EQUIP_UNIT;
    case 17:
    case 18:
    case 19:
    case 20:
        return ITEM_CLASS_EQUIP_MAG;
    case 28:
    case 29:
    case 30:
    case 40:
    case 44:
        return ITEM_CLASS_EQUIP_CONSUMABLE;
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
        return ITEM_CLASS_EQUIP_OTHER;
    case 15:
    case 16:
        return ITEM_CLASS_EQUIP_SPECIAL;
    default:
        return ITEM_CLASS_EQUIP_UNKNOWN;
    }
}
