// FUN_020a47bc - readable. matched: src/arm9/FUN_020a47bc.c
/* Destroy the bounded HUD slot widget via its deleting destructor and hide its text layer. */
#include <psz_ui_v2.h>

void HudSlotGroup_ClearSlot(HudSlotGroup *group, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < HUD_SLOT_GROUP_COUNT) {
        UiVtableObj *widget = group->widgets[slot_idx];
        void *text_layer;

        if (widget) {
            UI_DELETE_VIRTUAL(widget);
            group->widgets[slot_idx] = 0;
        }
        text_layer = group->text_layers[slot_idx];
        if (text_layer)
            TextLayer_SetVisible(text_layer, 0);
    }
}
