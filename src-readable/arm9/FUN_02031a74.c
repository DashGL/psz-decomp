// FUN_02031a74 - readable. matched: src/arm9/FUN_02031a74.c
/* Return the global QuestManager singleton pointer. */
#include <psz_scene.h>

extern QuestManager *g_QuestManager;

QuestManager *QuestManager_GetInstance(void)
{
    return g_QuestManager;
}
