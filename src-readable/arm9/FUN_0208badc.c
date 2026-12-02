// FUN_0208badc - readable. matched: src/arm9/FUN_0208badc.c
/* Return 1 if the item at the given inventory slot can be discarded or sold (not equipped or protected). */
#include <psz_ui_v6.h>

s32 ItemSlot_CanDiscardOrSell(void *owner, ItemCodeKey *item_key, s32 bag_slot)
{
    switch (item_key->bytes[0]) {
    case ITEM_KIND_WEAPON:
        if (bag_slot == UiV6_GetEquippedWeaponSlot(UiV6_GetPlayerSession()))
            return 0;
        if (UiV6_ItemMatchesSubKind(item_key, ITEM_SUBKIND_SPECIAL_WEAPON))
            return 0;
        break;
    case ITEM_KIND_ARMOR:
        if (bag_slot == UiV6_GetEquippedArmorSlot(UiV6_GetPlayerSession()))
            return 0;
        break;
    case ITEM_KIND_UNIT: {
        s32 unit_slot;
        for (unit_slot = 0; unit_slot < ITEM_UNIT_EQUIP_SLOT_COUNT; unit_slot++) {
            if (bag_slot == UiV6_GetEquippedUnitSlot(UiV6_GetPlayerSession(), UIV6_TO_U8(unit_slot)))
                return 0;
        }
        break;
    }
    case ITEM_KIND_CONSUMABLE:
        if (UiV6_ItemMatchesSubKind(item_key, ITEM_SUBKIND_PROTECTED_3) &&
            UIV6_TO_S32(item_key->bytes[2]) > ITEM_SUBKIND_SPECIAL_ID_MIN &&
            UIV6_TO_S32(item_key->bytes[2]) <= ITEM_SUBKIND_SPECIAL_ID_MAX)
            return 0;
        break;
    }
    return 1;
}
