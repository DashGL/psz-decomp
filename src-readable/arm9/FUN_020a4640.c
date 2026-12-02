// FUN_020a4640 - readable. matched: src/arm9/FUN_020a4640.c
/* Recreate the 2x2 grid of touch-menu slot widgets, chain their text strides, and refresh visibility. */
#include <psz_ui_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void TouchMenuSlotGroup_RebuildGrid(TouchMenuSlotGroup *group)
{
    s32 slot_idx;
    s32 next_offset = 1;

    for (slot_idx = 0; slot_idx < TOUCH_MENU_SLOT_COUNT; slot_idx++) {
        s32 pos_x = (slot_idx % 2) * TOUCH_MENU_GRID_STEP_X + TOUCH_MENU_GRID_BASE_X;
        s32 pos_y = (slot_idx >> 1) * TOUCH_MENU_GRID_STEP_Y + TOUCH_MENU_GRID_BASE_Y;
        TouchMenuSlotWidget *widget;

        if (group->slots[slot_idx]) {
            delete group->slots[slot_idx];
            group->slots[slot_idx] = 0;
        }
        widget = TouchMenuSlotWidget_AllocNew(TOUCH_MENU_PANEL_BYTES);
        if (widget)
            widget = TouchMenuSlotWidget_InitAt(widget, next_offset, pos_x, pos_y);
        group->slots[slot_idx] = widget;
        next_offset += widget->text_stride;
    }
    UiV6_TouchMenuRefreshGrid(group, 1);
}

#ifdef __cplusplus
}
#endif
