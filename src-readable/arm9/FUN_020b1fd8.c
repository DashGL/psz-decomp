// FUN_020b1fd8 - readable. matched: src/arm9/FUN_020b1fd8.c
/* Construct a sub-screen BG menu controller, initialize its screen/sprite layout, and load its archive. */
#include <psz_ui_v7.h>

SubBgMenuCtrl *SubBgMenu_Ctor(SubBgMenuCtrl *menu, s32 entry_cnt)
{
    SubBgSpritePreset spr_cfg;
    s32 arc_path;

    ScrollListBase_Ctor(menu, 0, 0);
    menu->vtable = g_SubBgMenuVtable;
    menu->init_count = entry_cnt;
    BgResHandle_Init(&menu->vram_ctx);
    menu->archive_handle = NPC_ACTION_NONE;
    UiSpriteObj_Init(menu->sprite_obj);
    menu->menu_state = SUBBG_MENU_INIT_STATE;
    menu->entry_count = menu->init_count;
    menu->cursor_idx = 0;
    menu->menu_flags = 0;
    G2_SetVisiblePlaneMask(8);
    SubBg_ConfigureScreen(0, 1, 4, 4);
    BgLayout_LoadRes(UIV7_TO_S32(&menu->vram_ctx), &g_SubBgMenuResName, 7, 4, 4);
    UiV7_CpuClearFast(Gx_GetSubBgScreenBase(), SCROLL_LIST_VRAM_CLEAR_LEN);
    spr_cfg = g_SubBgSpriteInit;
    UiSpriteObj_Configure(menu->sprite_obj, &spr_cfg);
    UiSprite_SetVisible(menu->sprite_obj, 0);
    arc_path = g_SubBgMenuArcPath;
    menu->archive_handle = ArcMgr_LoadSync(ArcMgr_GetInstance(), UIV7_AS_PTR(void, arc_path), UIV7_AS_PTR(void, arc_path), 2);
    return menu;
}
