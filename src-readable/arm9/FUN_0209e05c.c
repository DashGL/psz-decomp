// FUN_0209e05c - readable. matched: src/arm9/FUN_0209e05c.c
/* Map an item descriptor key to its text bank index in the primary text table manager. */
#include <psz_ui_v3.h>

s32 ItemDesc_ResolveBankId(const ItemDescKey *desc)
{
    s32 bank_id = ITEM_TEXT_BANK_NONE;

    switch (desc->category) {
    case ITEM_TEXT_CAT_WEAPON:
        bank_id = desc->subtype;
        if (bank_id == ITEM_TEXT_SUBTYPE_MAG)
            bank_id = ITEM_DESC_BANK_MAG;
        else
            bank_id = g_ItemDescWeaponBankBase[desc->tier_id] + bank_id - 1;
        break;
    case ITEM_TEXT_CAT_ARMOR:
        bank_id = g_ItemDescArmorBankBase[desc->tier_id] + desc->subtype;
        break;
    case ITEM_TEXT_CAT_UNIT:
        bank_id = ITEM_TEXT_BANK_UNIT;
        break;
    case ITEM_TEXT_CAT_CONSUMABLE:
        bank_id = desc->subtype + ITEM_DESC_BANK_CONSUMABLE_BASE;
        break;
    }
    return bank_id;
}
