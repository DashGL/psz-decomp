// FUN_020907f8 - readable. matched: src/arm9/FUN_020907f8.c
/* Destroy and clear the global SubHudMgr singleton if allocated. */
#include <psz_msg_ui.h>

void SubHudMgr_Destroy(void)
{
    SubHudMgr *hud_mgr = g_SubHudMgr;

    if (hud_mgr) {
        if (hud_mgr) {
            SubHudMgr_Dtor(hud_mgr);
            psz_delete(hud_mgr);
        }
        g_SubHudMgr = 0;
    }
}
