// FUN_020af0a4 - readable. matched: src/arm9/FUN_020af0a4.c
/* Run full UI dialog panel teardown (text, child items, archive slot, base context) and free the panel. */
#include <psz_ui_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void *UiDialogPanel_Delete(UiDialogPanel *panel)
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
    psz_delete(panel);
    return panel;
}

#ifdef __cplusplus
}
#endif
