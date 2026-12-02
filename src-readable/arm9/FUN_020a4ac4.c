// FUN_020a4ac4 - readable. matched: src/arm9/FUN_020a4ac4.c
/* Destroy the PictoChat UI object, releasing its sprite slot and sub-window and freeing its allocation. */
#include <psz_ui_v5.h>

PictoChatUi *PictoChatUi_Delete(PictoChatUi *ui)
{
    ui->vtable = g_PictoChatUiVtable;
    ui->sub_vtable = g_PictoChatUiSubVtable;
    if (ui->sprite_slot != PICTOCHAT_SLOT_NONE)
        SpriteMgr_ReleaseSlot(SpriteMgr_GetInstance(), &ui->sprite_slot);
    PictoChatUi_ClearResources(ui);
    g_PictoChatSys.active_ui = 0;
    PictoChatUiSub_Dtor(&ui->sub_vtable);
    UiBaseWindow_Dtor(ui);
    UiHeap_Free(ui);
    return ui;
}
