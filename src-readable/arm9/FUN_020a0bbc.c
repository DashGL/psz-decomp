// FUN_020a0bbc - readable. matched: src/arm9/FUN_020a0bbc.c
/* Unload both message banks owned by a catalog dialog and free its optional index mapping buffer. */
#include <psz_ui_v3.h>

void CatalogDialog_UnloadBanks(CatalogDialogBanks *dialog)
{
    void *msg_mgr = MsgMgr_GetInstance();

    if (msg_mgr) {
        if (dialog->primary_bank >= 0) {
            MsgMgr_UnloadBank(msg_mgr, dialog->primary_bank);
            dialog->primary_bank = CATALOG_BANK_NONE;
        }
        if (dialog->secondary_bank >= 0) {
            MsgMgr_UnloadBank(msg_mgr, dialog->secondary_bank);
            dialog->secondary_bank = CATALOG_BANK_NONE;
        }
    }
    dialog->active_cursor = 0;
    if (dialog->index_map) {
        psz_delete_buf(dialog->index_map);
        dialog->index_map = 0;
    }
}
