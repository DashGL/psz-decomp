// FUN_0208aff0 - readable. matched: src/arm9/FUN_0208aff0.c
/* Render a unit item's frame, attribute label, and six elemental resistance icons in the item detail panel. */
#include <psz_ui_v6.h>

void ItemDescPanel_DrawUnitResistIcons(ItemDescPanel *panel, ItemAttrRecord *record)
{
    ItemResistIconSet icon_set;
    u32 elem_idx;
    s32 attr_slot;

    UiV6_DrawSpriteAt(ITEM_DESC_FRAME_ICON_ID, ITEM_DESC_FRAME_ICON_X, ITEM_DESC_FRAME_ICON_Y,
        panel->sprite_layer);
    attr_slot = UiV6_ResolveItemAttrSlot(panel, record);
    if (!panel->label_loaded) {
        void *label_text = UiV6_GetItemAttrLabel(record->attr_ids[attr_slot], 0);
        if (label_text) {
            UiV6_DrawTextLabel(panel->secondary_text, label_text, ITEM_DESC_UNIT_TEXT_X,
                ITEM_DESC_UNIT_TEXT_Y, ITEM_DESC_TEXT_ALIGN_CENTER);
            panel->label_loaded = 1;
        }
    }
    icon_set = g_ItemResistIcons;
    {
        const ItemAttrRecord *shifted = ITEM_ATTR_SLIDE(record, attr_slot);
        s32 active_elem = shifted->attr_ids[0] - ITEM_DESC_UNIT_BASE_ATTR;
        s32 draw_x = ITEM_DESC_UNIT_START_X;

        for (elem_idx = 0; elem_idx < ITEM_DESC_UNIT_ICON_COUNT; elem_idx++, draw_x += ITEM_DESC_UNIT_STEP_X) {
            if (active_elem == elem_idx || shifted->attr_ids[0] == ITEM_DESC_UNIT_ALL_ATTR)
                UiV6_DrawSpriteAt(icon_set.icon_ids[elem_idx], draw_x, ITEM_DESC_UNIT_ICON_Y, panel->sprite_layer);
            else
                UiV6_DrawSpriteAt(ITEM_DESC_UNIT_EMPTY_ICON_ID, draw_x, ITEM_DESC_UNIT_ICON_Y, panel->sprite_layer);
        }
    }
}
