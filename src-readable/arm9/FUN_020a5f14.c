// FUN_020a5f14 - readable. matched: src/arm9/FUN_020a5f14.c
/* Invoke the active HUD dialog object's virtual close handler if one is bound. */
#include <psz_hud_sys.h>

void HudDialogMgr_CloseObj(void)
{
    HudVirtualObj *dialog_obj = g_DialogMgrWords.dialog_obj;

    if (dialog_obj)
        dialog_obj->vtable->on_close(dialog_obj);
}
