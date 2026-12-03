// FUN_020aef80 - readable. matched: src/arm9/FUN_020aef80.c
/* Construct a scrollable list UI controller, clamp its initial cursor row, and initialize its BG and entries. */
#include <psz_ui_v7.h>

ScrollListUi *ScrollListUi_Ctor(ScrollListUi *ui, s32 mode, s32 init_sel)
{
    s32 total_cnt;

    ScrollListBase_Ctor(ui, 0x40, 1);
    ui->vtable = &g_ScrollListVtable;
    ui->list_mode = mode;
    BgResHandle_Init(&ui->bg_res);
    UiSpriteObj_Init(ui->sprite_ctx);
    ui->cursor_row = 0;
    ui->archive_handle = NPC_ACTION_NONE;
    ui->secondary_handle = NPC_ACTION_NONE;
    ui->total_entries = ScrollList_QueryTotalCount();
    ui->scroll_flags = 0;
    UiV7_MemZero(ui->clear_block, 0x10);
    total_cnt = ui->total_entries;
    if (init_sel >= total_cnt)
        init_sel = total_cnt - 1;
    if (init_sel < 0)
        init_sel = 0;
    if (init_sel < SCROLL_LIST_VISIBLE_ROWS)
        ui->cursor_row = init_sel;
    else if (init_sel + SCROLL_LIST_VISIBLE_ROWS > total_cnt) {
        s32 row_off = (init_sel + SCROLL_LIST_VISIBLE_ROWS) - total_cnt;
        ui->cursor_row = row_off;
        if (row_off >= SCROLL_LIST_VISIBLE_ROWS)
            ui->cursor_row = SCROLL_LIST_VISIBLE_ROWS - 1;
    }
    ui->item_count = ui->total_entries;
    ui->selected_idx = init_sel;
    if (ui->list_mode < 0 || ui->list_mode >= 2)
        ui->list_mode = 0;
    ScrollListUi_InitBg(ui);
    ScrollListUi_SetupEntries(ui);
    ScrollListUi_RefreshView(ui);
    return ui;
}
