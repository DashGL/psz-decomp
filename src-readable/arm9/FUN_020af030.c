// FUN_020af030 - readable. matched: src/arm9/FUN_020af030.c
/* Destroy a UI dialog panel's text widget, four child sub-items, archive slot, and base context. */
#include <psz_ui_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

UiDialogPanel *UiDialogPanel_DtorA(UiDialogPanel *panel)
{
    panel->vtbl = g_UiDialogPanelVtbl;
    UiV6_TextObjSetVisible(panel->text_obj, 0);
    UiV6_TextObjReset(panel->text_obj);
    for (s32 sub_idx = 0; sub_idx < UI_DIALOG_SUB_COUNT; sub_idx++) {
        if (panel->sub_items[sub_idx]) {
            if (panel->sub_items[sub_idx]) {
                delete panel->sub_items[sub_idx];
                panel->sub_items[sub_idx] = 0;
            }
        }
    }
    if (panel->archive_slot != -1)
        UiV6_ArchiveReleaseSlot(UiV6_GetArchiveMgr(), &panel->archive_slot);
    UiV6_DialogPanelClear(panel);
    UiV6_TextObjDtor(panel->text_obj);
    UiV6_TouchMenuBaseDtor(panel->base_ctx);
    return panel;
}

#ifdef __cplusplus
}
#endif
