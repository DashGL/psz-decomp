// FUN_0208af0c - readable. matched: src/arm9/FUN_0208af0c.c
/* Render an armor item's frame, attribute label, defense icon, and numeric stat in the item detail panel. */
#include <psz_ui_v6.h>

void ItemDescPanel_DrawArmorInfo(ItemDescPanel *panel, ItemAttrRecord *record)
{
    s32 attr_slot = UiV6_ResolveItemAttrSlot(panel, record);
    s32 num_pos[2];
    void *num_renderer;

    UiV6_DrawSpriteAt(ITEM_DESC_FRAME_ICON_ID, ITEM_DESC_FRAME_ICON_X, ITEM_DESC_FRAME_ICON_Y,
        panel->sprite_layer);
    if (!panel->label_loaded) {
        void *label_text = UiV6_GetItemAttrLabel(record->attr_ids[attr_slot], 0);
        if (label_text) {
            UiV6_DrawTextLabel(panel->primary_text, label_text, 0, ITEM_DESC_ARMOR_TEXT_Y,
                ITEM_DESC_TEXT_ALIGN_CENTER);
            panel->label_loaded = 1;
        }
    }
    UiV6_DrawSpriteAt(ITEM_DESC_ARMOR_ICON_ID, ITEM_DESC_ARMOR_ICON_X, ITEM_DESC_ARMOR_ICON_Y,
        panel->sprite_layer);
    num_renderer = UiV6_GetNumRenderer();
    if (num_renderer) {
        s32 stat_value;
        num_pos[0] = g_ItemDescLayout.armor_num_x;
        num_pos[1] = g_ItemDescLayout.armor_num_y;
        stat_value = UiV6_CalcItemAttrValue(record->attr_ids[attr_slot], record->attr_vals[attr_slot]);
        UiV6_DrawNumberAt(num_renderer, num_pos, ITEM_DESC_NUM_DIGITS_2, ITEM_DESC_NUM_STYLE_ARMOR,
            stat_value, ITEM_DESC_NUM_NONE, ITEM_DESC_NUM_NONE, ITEM_DESC_NUM_FLAGS_DEFAULT, 0);
    }
}
