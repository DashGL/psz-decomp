// FUN_020a5130 - readable. matched: src/arm9/FUN_020a5130.c
/* Close active dialog and chat panels and clear pending touch menu request state. */
#include <psz_hud_sys.h>

void TouchMenuMgr_Shutdown(void)
{
    HudDialogMgr_CloseObj();
    HudChatPanel_DestroyObj();
    g_MenuMgrWords.request_pending = 0;
    g_MenuMgrWords.pending_request = 0;
}
