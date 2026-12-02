// FUN_020a43fc - readable. matched: src/arm9/FUN_020a43fc.c
/* Allocate and construct the global 2D HUD manager singleton if not already created. */
#include <psz_ui_v2.h>

void HudMgr_CreateSingleton(void)
{
    if (!g_HudMgrSingleton) {
        void *hud_mgr = psz_new(HUD_MGR_BYTES);

        if (hud_mgr)
            hud_mgr = HudMgr_Ctor(hud_mgr);
        g_HudMgrSingleton = hud_mgr;
    }
}
