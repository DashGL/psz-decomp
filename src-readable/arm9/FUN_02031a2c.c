// FUN_02031a2c - readable. matched: src/arm9/FUN_02031a2c.c
/* Allocate and construct the global QuestManager singleton and its stage sub-manager. */
#include <psz_scene.h>

extern QuestManager *g_QuestManager;

void QuestManager_Create(void)
{
    QuestManager *mgr = psz_new(QUEST_MANAGER_BYTES);

    if (mgr)
        mgr = QuestManager_Ctor(mgr);
    g_QuestManager = mgr;
    StageSubMgr_Create();
}
