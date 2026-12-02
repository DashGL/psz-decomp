// FUN_020a0ca4 - readable. matched: src/arm9/FUN_020a0ca4.c
/* Release the catalog dialog work buffer if allocated, then free the dialog object. */
#include <psz_ui_v2.h>

CatalogDialog *CatalogDialog_Delete(CatalogDialog *dialog)
{
    dialog->vtable = g_CatalogDialogVtable;
    if (dialog->work_buf) {
        psz_delete_buf(dialog->work_buf);
        dialog->work_buf = 0;
    }
    psz_delete(dialog);
    return dialog;
}
