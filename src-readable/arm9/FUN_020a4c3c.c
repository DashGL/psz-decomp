// FUN_020a4c3c - readable. matched: src/arm9/FUN_020a4c3c.c
/* Bind a button record array, clear per-button flags, copy initial masks, and reset selection. */
#include <psz_ui_v2.h>

void TouchButtonGrid_BindRecords(TouchButtonGrid *grid, TouchBtnRecord *btn_records, s32 btn_count)
{
    s32 btn_idx;

    grid->records = btn_records;
    grid->record_count = btn_count;
    MI_CpuFill8(grid->btn_flags, 0, TOUCH_BTN_STATE_BYTES);
    for (btn_idx = 0; btn_idx < grid->record_count; btn_idx++)
        grid->btn_flags[btn_idx] = grid->records[btn_idx].init_flags;
    grid->active_index = TOUCH_BTN_INDEX_NONE;
    grid->hover_state = 0;
}
