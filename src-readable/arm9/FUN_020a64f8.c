// FUN_020a64f8 - readable. matched: src/arm9/FUN_020a64f8.c
/* Run the deleting destructor for the PictoChat preset selector UI, persisting preferences and freeing memory. */
#include <psz_ui_v7.h>

PictoPresetUi *PictoPresetUi_Delete(PictoPresetUi *ui)
{
    u32 name_mgr;
    void *sub_obj;

    ui->vtable = g_PictoPresetMainVtable;
    ui->sub_vtable = g_PictoPresetSubVtable;
    PictoOverlay_Close();
    name_mgr = AllyNameMgr_GetInstance();
    if (name_mgr && ui->name_slot_idx >= 0)
        AllyNameMgr_ReleaseSlot(name_mgr, ui->name_slot_idx);
    sub_obj = ui->sprite_obj;
    if (sub_obj) {
        UiSprite_SetVisible(sub_obj, 0);
        sub_obj = ui->sprite_obj;
        if (sub_obj)
            UIV7_VTBL_DELETE(sub_obj);
    }
    sub_obj = ui->list_obj;
    if (sub_obj) {
        s32 preset_mode = ui->ui_mode;
        if (preset_mode == 2)
            g_PictoPresetGlobals.saved_slot_c = UIV7_AS_PTR(PictoPresetListObj, sub_obj)->selected_idx;
        else if (preset_mode == 3)
            g_PictoPresetGlobals.saved_slot_a = UIV7_AS_PTR(PictoPresetListObj, sub_obj)->selected_idx;
        sub_obj = ui->list_obj;
        if (sub_obj)
            UIV7_VTBL_DELETE(sub_obj);
    }
    if (ui->archive_handle != NPC_ACTION_NONE)
        ArcMgr_ReleaseHandle(ArcMgr_GetInstance(), &ui->archive_handle);
    if (ui->ui_mode == 0) {
        PictoPresetSelected *active_list = PictoPresetUi_GetActiveList();
        if (active_list)
            g_PictoPresetGlobals.saved_slot_b = active_list->cursor_index;
    }
    g_PictoPresetGlobals.active_flag = 0;
    PictoUiBase_Dtor(ui);
    UiHeap_Free(ui);
    return ui;
}
