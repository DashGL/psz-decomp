// FUN_020a4b18 - readable. matched: src/arm9/FUN_020a4b18.c
/* Destruct an embedded PictoChat UI sub-object, releasing its sprite slot and clearing the active UI flag. */
#include <psz_ui_v5.h>

PictoChatUi *PictoChatUi_Dtor(PictoChatUi *ui)
{
    ui->vtable = g_PictoChatUiVtable;
    ui->sub_vtable = g_PictoChatUiSubVtable;
    if (ui->sprite_slot != PICTOCHAT_SLOT_NONE)
        SpriteMgr_ReleaseSlot(SpriteMgr_GetInstance(), &ui->sprite_slot);
    PictoChatUi_ClearResources(ui);
    g_PictoChatSys.active_ui = 0;
    PictoChatUiSub_Dtor(&ui->sub_vtable);
    UiBaseWindow_Dtor(ui);
    return ui;
}
