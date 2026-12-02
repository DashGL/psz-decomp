// FUN_020a0cc8 - readable. matched: src/arm9/FUN_020a0cc8.c
/* Release the catalog dialog work buffer if allocated without freeing the dialog itself. */
#include <psz_ui_v2.h>

CatalogDialog *CatalogDialog_Dtor(CatalogDialog *dialog)
{
    dialog->vtable = g_CatalogDialogVtable;
    if (dialog->work_buf) {
        psz_delete_buf(dialog->work_buf);
        dialog->work_buf = 0;
    }
    return dialog;
}
