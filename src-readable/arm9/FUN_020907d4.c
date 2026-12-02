// FUN_020907d4 - readable. matched: src/arm9/FUN_020907d4.c
/* Lazily allocate and initialize the global SubHudMgr singleton. */
#include <psz_msg_ui.h>

void SubHudMgr_Create(void)
{
    if (!g_SubHudMgr) {
        SubHudMgr *hud_mgr = psz_new(sizeof(SubHudMgr));

        if (hud_mgr)
            hud_mgr = SubHudMgr_Ctor(hud_mgr);
        g_SubHudMgr = hud_mgr;
    }
}
