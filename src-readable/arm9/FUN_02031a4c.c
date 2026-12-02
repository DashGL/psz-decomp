// FUN_02031a4c - readable. matched: src/arm9/FUN_02031a4c.c
/* Destroy the stage sub-manager and tear down the global QuestManager singleton. */
#include <psz_scene.h>

extern QuestManager *g_QuestManager;

void QuestManager_Destroy(void)
{
    QuestManager *mgr;

    StageSubMgr_Destroy();
    mgr = g_QuestManager;
    if (mgr) {
        if (mgr) {
            QuestManager_Dtor(mgr);
            psz_delete(mgr);
        }
        g_QuestManager = 0;
    }
}
