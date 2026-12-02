// FUN_02072ba4 - readable. matched: src/arm9/FUN_02072ba4.c
/* Invoke the enter callback for a valid quest scene index surrounded by pre/post hooks. */
#include <psz_action_ui.h>

void QuestSceneFlow_InvokeEnter(void *flow, int scene_id)
{
    ActionUiBool in_range = ACTION_UI_FALSE;

    if (scene_id > -1 && scene_id < QUEST_SCENE_MAX_COUNT)
        in_range = ACTION_UI_TRUE;
    if (in_range != ACTION_UI_FALSE) {
        QuestScene_PreEnterHook();
        g_QuestSceneEnterTable[scene_id][0]();
        QuestScene_PostEnterHook();
    }
}
