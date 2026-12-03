// FUN_020b2120 - readable. matched: src/arm9/FUN_020b2120.c
/* Run the deleting destructor for a sub-screen BG menu controller, clearing VRAM and freeing memory. */
#include <psz_ui_v7.h>

SubBgMenuCtrl *SubBgMenu_Delete(SubBgMenuCtrl *menu)
{
    u32 clear_bytes;

    menu->vtable = g_SubBgMenuVtable;
    UiSprite_SetVisible(menu->sprite_obj, 0);
    UiSpriteObj_Release(menu->sprite_obj);
    if (menu->archive_handle != NPC_ACTION_NONE)
        ArcMgr_ReleaseHandle(ArcMgr_GetInstance(), &menu->archive_handle);
    clear_bytes = UIV7_VOLATILE_U32(menu->vram_ctx->bg_clear_size);
    UiV7_CpuClearFast(UiV7_VramGetBgCharPtr(), clear_bytes);
    clear_bytes = UIV7_VOLATILE_U32(menu->vram_ctx->obj_clear_size);
    UiV7_CpuClearFast(UiV7_VramGetObjCharPtr(), clear_bytes);
    UiSpriteObj_Dtor(menu->sprite_obj);
    StageHudRes_ReleaseInner(&menu->vram_ctx);
    psz_delete(menu);
    return menu;
}
