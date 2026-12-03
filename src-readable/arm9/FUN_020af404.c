// FUN_020af404 - readable. matched: src/arm9/FUN_020af404.c
/* Configure the scroll list UI's BG3 hardware register, load its BG layout, and open its UI archive. */
#include <psz_ui_v7.h>

#pragma opt_propagation off

void ScrollListUi_InitBg(ScrollListUi *ui)
{
    s32 scr_base;
    s32 char_base;
    s32 arc_path;

    G2_SetVisiblePlaneMask(2);
    ScrollListUi_SetupBgWindow(0, 0, 4, 4, 0);
    UiV7_CpuClearFast(Gx_GetSubBgCharBase(), SCROLL_LIST_VRAM_CLEAR_LEN);
    char_base = 1;
    scr_base = 0;
    G2_SetVisiblePlaneMask(8);
    UIV7_BG3_SET_MODE_SCROLL(char_base, scr_base);
    if (ui->list_mode == 0)
        BgLayout_LoadRes(UIV7_TO_S32(&ui->bg_res), UIV7_AS_PTR(void, g_ScrollListBgResA), 3, 0, 1);
    else
        BgLayout_LoadRes(UIV7_TO_S32(&ui->bg_res), UIV7_AS_PTR(void, g_ScrollListBgResB), 3, 0, 1);
    arc_path = g_ScrollListArcPath;
    ui->archive_handle = ArcMgr_LoadSync(ArcMgr_GetInstance(), UIV7_AS_PTR(void, arc_path), UIV7_AS_PTR(void, arc_path), 1);
}
