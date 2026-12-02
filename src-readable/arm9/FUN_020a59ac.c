// FUN_020a59ac - readable. matched: src/arm9/FUN_020a59ac.c
/* Free the optional global HUD dialog heap buffer and clear its pointer slot. */
#include <psz_hud_sys.h>

void HudDialogMgr_FreeBuffer(void)
{
    void *buf_ptr = g_DialogMgrRaw.dialog_buf;

    if (buf_ptr) {
        psz_delete(buf_ptr);
        g_DialogMgrRaw.dialog_buf = 0;
    }
}
