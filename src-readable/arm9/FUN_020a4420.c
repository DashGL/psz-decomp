// FUN_020a4420 - readable. matched: src/arm9/FUN_020a4420.c
/* Destroy and free the global 2D HUD manager singleton, then clear its pointer. */
#include <psz_ui_v2.h>

void HudMgr_DestroySingleton(void)
{
    UI_SAFE_DESTROY_SINGLETON(g_HudMgrSingleton, HudMgr_Dtor);
}
