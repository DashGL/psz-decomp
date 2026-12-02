// FUN_02031c14 - readable. matched: src/arm9/FUN_02031c14.c
/* Start the default story quest descriptor on slot 0 and load primary message banks. */
#include <psz_scene.h>

extern QuestManager *g_QuestManager;

void QuestManager_InitStoryQuest(QuestManager *mgr)
{
    QuestManager *global_mgr = g_QuestManager;

    QuestManager_StartSlotQuest(global_mgr, QuestStory_GetDefaultDesc(), 0, 0, 0);
    QuestManager_LoadMsgBanks(mgr, 0);
}
