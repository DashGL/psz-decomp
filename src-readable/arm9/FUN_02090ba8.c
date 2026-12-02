// FUN_02090ba8 - readable. matched: src/arm9/FUN_02090ba8.c
/* Lazily allocate the global sub-HUD manager singleton and refresh its active audio handle. */
#include <psz_ui_v4.h>

void SubHudMgr_EnsureInit(void)
{
    if (!g_SubHudMgrInstance) {
        SubHudMgr *alloc_mgr = psz_new(SUB_HUD_MGR_BYTES);

        if (alloc_mgr)
            alloc_mgr = SubHudMgr_Ctor(alloc_mgr);
        g_SubHudMgrInstance = alloc_mgr;
    }
    g_SubHudMgrInstance->sound_handle = SubHudAudio_GetHandle();
}
