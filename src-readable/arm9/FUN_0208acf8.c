// FUN_0208acf8 - readable. matched: src/arm9/FUN_0208acf8.c
/* Render a weapon's attribute label, calculated stat number, and category icon in the item detail panel. */
#include <psz_ui_v6.h>

void ItemDescPanel_DrawWeaponInfo(ItemDescPanel *panel, ItemAttrRecord *record)
{
    s32 attr_slot = UiV6_ResolveItemAttrSlot(panel, record);
    s32 stat_value = UiV6_CalcItemAttrValue(record->attr_ids[attr_slot], record->attr_vals[attr_slot]);
    s32 num_pos[2];
    void *num_renderer;

    if (!panel->label_loaded) {
        void *label_text = UiV6_GetItemAttrLabel(record->attr_ids[attr_slot], 0);
        if (label_text) {
            UiV6_DrawTextLabel(panel->primary_text, label_text, 0, 0, ITEM_DESC_TEXT_ALIGN_CENTER);
            panel->label_loaded = 1;
        }
    }
    num_pos[0] = g_ItemDescCoordTableDat[29];
    num_pos[1] = g_ItemDescCoordTableDat[30];
    num_renderer = UiV6_GetNumRenderer();
    if (num_renderer)
        UiV6_DrawNumberAt(num_renderer, num_pos, ITEM_DESC_NUM_DIGITS_2, ITEM_DESC_NUM_STYLE_WEAPON,
            stat_value, ITEM_DESC_NUM_NONE, ITEM_DESC_NUM_NONE, ITEM_DESC_NUM_FLAGS_DEFAULT, 0);
    UiV6_DrawSpriteAt(ITEM_DESC_WEAPON_ICON_ID, ITEM_DESC_WEAPON_ICON_X, ITEM_DESC_WEAPON_ICON_Y,
        UiV6_GetHudSubSheet(UiV6_GetHudDisplayMgr()));
}
