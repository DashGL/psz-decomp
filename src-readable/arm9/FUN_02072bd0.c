// FUN_02072bd0 - readable. matched: src/arm9/FUN_02072bd0.c
/* Invoke the exit callback for a valid quest scene index followed by its post-exit hook. */
#include <psz_action_ui.h>

void QuestSceneFlow_InvokeExit(void *flow, int scene_id)
{
    ActionUiBool in_range = ACTION_UI_FALSE;

    if (scene_id > -1 && scene_id < QUEST_SCENE_MAX_COUNT)
        in_range = ACTION_UI_TRUE;
    if (in_range != ACTION_UI_FALSE) {
        g_QuestSceneExitTable[scene_id][0]();
        QuestScene_PostExitHook();
    }
}
