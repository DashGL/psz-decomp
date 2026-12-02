// FUN_02072bf8 - readable. matched: src/arm9/FUN_02072bf8.c
/* Invoke the pre-update hook and per-frame update callback for a valid quest scene index. */
#include <psz_action_ui.h>

void QuestSceneFlow_InvokeUpdate(void *flow, int scene_id)
{
    ActionUiBool in_range = ACTION_UI_FALSE;

    if (scene_id > -1 && scene_id < QUEST_SCENE_MAX_COUNT)
        in_range = ACTION_UI_TRUE;
    if (in_range != ACTION_UI_FALSE) {
        QuestScene_PreUpdateHook();
        g_QuestSceneUpdateTable[scene_id][0]();
    }
}
