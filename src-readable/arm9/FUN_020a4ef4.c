// FUN_020a4ef4 - readable. matched: src/arm9/FUN_020a4ef4.c
/* Clear the selected bit on the current touch button and reset selection state fields. */
#include <psz_ui_v2.h>

void TouchButtonGrid_ClearSelection(TouchButtonGrid *grid)
{
    grid->btn_flags[grid->selected_index] &= ~TOUCH_BTN_SELECTED_BIT;
    grid->selected_index = TOUCH_BTN_INDEX_NONE;
    grid->prev_index = TOUCH_BTN_INDEX_NONE;
    grid->active_index = TOUCH_BTN_INDEX_NONE;
    grid->press_timer = 0;
}
