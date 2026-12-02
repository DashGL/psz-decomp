// FUN_020a0c00 - readable. matched: src/arm9/FUN_020a0c00.c
/* Look up the localized message entry for a non-negative catalog dialog item index. */
#include <psz_ui_v2.h>

void *CatalogDialog_GetEntryText(CatalogDialog *dialog, s32 entry_idx)
{
    void *msg_mgr = MsgMgr_GetInstance();

    if (!msg_mgr)
        return 0;
    if (entry_idx < 0)
        return 0;
    return MsgMgr_GetEntry(msg_mgr, dialog->msg_table_id, CATALOG_DLG_MSG_GROUP, entry_idx);
}
