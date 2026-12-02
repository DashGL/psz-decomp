// FUN_020a0ac8 - readable. matched: src/arm9/FUN_020a0ac8.c
/* Construct a catalog dialog state with default vtable, unset IDs, and cleared buffer. */
#include <psz_ui_v2.h>

CatalogDialog *CatalogDialog_Ctor(CatalogDialog *dialog)
{
    dialog->vtable = g_CatalogDialogVtable;
    dialog->msg_table_id = CATALOG_DLG_ID_NONE;
    dialog->selected_id = CATALOG_DLG_ID_NONE;
    dialog->state = 0;
    dialog->flags = 0;
    dialog->work_buf = 0;
    return dialog;
}
