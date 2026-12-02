// FUN_02072af0 - readable. matched: src/arm9/FUN_02072af0.c
/* Return the global QuestSceneFlow singleton, lazily constructing it if needed. */
#include <psz_action_ui.h>

void *QuestSceneFlow_GetInstance(void)
{
    if (!g_QuestSceneFlowSlots[1])
        QuestSceneFlow_Create();
    return g_QuestSceneFlowSlots[1];
}
