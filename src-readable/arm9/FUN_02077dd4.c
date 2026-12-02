// FUN_02077dd4 - readable. matched: src/arm9/FUN_02077dd4.c
/* Invoke and clear the quest tracker finish callback, resetting scene flow if in callback state. */
#include <psz_quest_data.h>

void QuestTracker_InvokeFinishCb(QuestTracker *tracker)
{
    QuestFinishCallback callback = tracker->finish_cb;

    if (callback)
        callback();
    tracker->finish_cb = 0;
    tracker->cb_pending = 0;
    if (QuestSceneFlow_GetInstance()->curr_state == QUEST_SCENE_FLOW_CALLBACK)
        QuestSceneFlow_RequestState(QuestSceneFlow_GetInstance(), 0, 1);
}
