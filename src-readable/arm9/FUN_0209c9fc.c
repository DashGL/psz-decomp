// FUN_0209c9fc - readable. matched: src/arm9/FUN_0209c9fc.c
/* Map an item descriptor key to its text bank index in the item text cache. */
#include <psz_ui_v3.h>

s32 ItemText_ResolveBankId(const ItemDescKey *desc)
{
    s32 bank_id = ITEM_TEXT_BANK_NONE;

    switch (desc->category) {
    case ITEM_TEXT_CAT_WEAPON:
        bank_id = desc->subtype;
        if (bank_id == ITEM_TEXT_SUBTYPE_MAG)
            bank_id = ITEM_TEXT_BANK_MAG;
        else
            bank_id = g_ItemTextWeaponBankBase[desc->tier_id] + bank_id - 1;
        break;
    case ITEM_TEXT_CAT_ARMOR:
        bank_id = g_ItemTextArmorBankBase[desc->tier_id] + desc->subtype;
        break;
    case ITEM_TEXT_CAT_UNIT:
        bank_id = ITEM_TEXT_BANK_UNIT;
        break;
    case ITEM_TEXT_CAT_CONSUMABLE:
        bank_id = desc->subtype + ITEM_TEXT_BANK_CONSUMABLE_BASE;
        break;
    }
    return bank_id;
}
