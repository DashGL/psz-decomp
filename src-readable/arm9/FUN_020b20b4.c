// FUN_020b20b4 - readable. matched: src/arm9/FUN_020b20b4.c
/* Destroy a sub-screen BG menu controller: hide/release sprite, unload archive, and clear BG/OBJ VRAM. */
#include <psz_ui_v7.h>

SubBgMenuCtrl *SubBgMenu_DtorA(SubBgMenuCtrl *menu)
{
    menu->vtable = g_SubBgMenuVtable;
    UiSprite_SetVisible(menu->sprite_obj, 0);
    UiSpriteObj_Release(menu->sprite_obj);
    if (menu->archive_handle != NPC_ACTION_NONE)
        ArcMgr_ReleaseHandle(ArcMgr_GetInstance(), &menu->archive_handle);
    {
        SubBgVramMeta *vram_meta = menu->vram_ctx;
        s32 clear_len = UIV7_VOLATILE_S32(vram_meta->bg_clear_size);
        UiV7_CpuClearFast(UiV7_VramGetBgCharPtr(vram_meta), clear_len);
    }
    {
        SubBgVramMeta *vram_meta = menu->vram_ctx;
        s32 clear_len = UIV7_VOLATILE_S32(vram_meta->obj_clear_size);
        UiV7_CpuClearFast(UiV7_VramGetObjCharPtr(vram_meta), clear_len);
    }
    UiSpriteObj_Dtor(menu->sprite_obj);
    StageHudRes_ReleaseInner(&menu->vram_ctx);
    return menu;
}
