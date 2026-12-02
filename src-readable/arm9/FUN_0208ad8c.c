// FUN_0208ad8c - readable. matched: src/arm9/FUN_0208ad8c.c
/* Render a mag's attribute label, category icon, and numeric stat when the number renderer is available. */
#include <psz_ui_v6.h>

void ItemDescPanel_DrawMagInfo(ItemDescPanel *panel, ItemAttrRecord *record)
{
    void *num_renderer = UiV6_GetNumRenderer();

    if (num_renderer) {
        s32 attr_slot = UiV6_ResolveItemAttrSlot(panel, record);
        s32 stat_value;
        UiVec2Fx num_pos;

        if (!panel->label_loaded) {
            void *label_text = UiV6_GetItemAttrLabel(record->attr_ids[attr_slot], 0);
            if (label_text) {
                UiV6_DrawTextLabel(panel->primary_text, label_text, 0, 0, ITEM_DESC_TEXT_ALIGN_CENTER);
                panel->label_loaded = 1;
            }
        }
        UiV6_DrawSpriteAt(ITEM_DESC_MAG_ICON_ID, ITEM_DESC_MAG_ICON_X, ITEM_DESC_MAG_ICON_Y,
            UiV6_GetHudSubSheet(UiV6_GetHudDisplayMgr()));
        stat_value = UiV6_CalcItemAttrValue(record->attr_ids[attr_slot], record->attr_vals[attr_slot]);
        num_pos = UIV6_LOAD_VEC2(g_ItemDescCoordTableUnk, 23);
        UiV6_DrawNumberAt(num_renderer, &num_pos, ITEM_DESC_NUM_DIGITS_2, ITEM_DESC_NUM_STYLE_WEAPON,
            stat_value, ITEM_DESC_NUM_NONE, ITEM_DESC_NUM_NONE, ITEM_DESC_NUM_FLAGS_DEFAULT, 0);
    }
}
