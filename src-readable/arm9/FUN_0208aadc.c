// FUN_0208aadc - readable. matched: src/arm9/FUN_0208aadc.c
/* Look up an item's detail record, dispatch to its equipment-group renderer, and draw its rarity stars. */
#include <psz_ui_v6.h>

void ItemDescPanel_RenderDetail(ItemDescPanel *panel)
{
    ItemCodeKey key_copy = panel->item_key;
    ItemAttrRecord *record = UiV6_LookupItemRecord(&key_copy);

    if (record) {
        switch (UiV6_ClassifyItemEquipGroup(panel, record)) {
        case ITEM_EQUIP_GROUP_SWORD:
            UiV6_DrawSwordDetail(panel, record);
            break;
        case ITEM_EQUIP_GROUP_WEAPON:
            ItemDescPanel_DrawWeaponInfo(panel, record);
            break;
        case ITEM_EQUIP_GROUP_SHIELD:
            UiV6_DrawShieldDetail(panel, record);
            break;
        case ITEM_EQUIP_GROUP_ARMOR:
            ItemDescPanel_DrawArmorInfo(panel, record);
            break;
        case ITEM_EQUIP_GROUP_SLOT_EXT:
            UiV6_DrawSlotExtDetail(panel, record);
            break;
        case ITEM_EQUIP_GROUP_UNIT:
            ItemDescPanel_DrawUnitResistIcons(panel, record);
            break;
        case ITEM_EQUIP_GROUP_MAG:
            ItemDescPanel_DrawMagInfo(panel, record);
            break;
        }
        ItemDescPanel_DrawRarityStars(panel, record->rarity_minus_one + 1);
    }
}
