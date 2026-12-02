// FUN_020b0ed0 - readable. matched: src/arm9/FUN_020b0ed0.c
/* Return 1 when dialog->state equals UI_DIALOG_STATE_READY (5), otherwise 0. */
#include <psz_shop_ui.h>

int UiDialog_IsStateReady(const UiDialogObj *dialog)
{
    if (dialog->state == UI_DIALOG_STATE_READY)
        return 1;
    return 0;
}
