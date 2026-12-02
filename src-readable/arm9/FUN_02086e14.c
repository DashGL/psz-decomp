// FUN_02086e14 - readable. matched: src/arm9/FUN_02086e14.c
/* Destroy and delete the global SaveMgr instance if present, then shut down the save subsystem. */
#include <psz_gameplay_v3.h>

void SaveMgr_DestroyGlobal(void)
{
    SaveMgr *save_mgr = g_SaveMgr;
    GP3_SAFE_DELETE(save_mgr,
                    Gp3_SaveMgrDtor(save_mgr); psz_delete(save_mgr),
                    g_SaveMgr = 0);
    Gp3_SaveSystemShutdown();
}
