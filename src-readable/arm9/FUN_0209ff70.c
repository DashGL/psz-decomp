// FUN_0209ff70 - readable. matched: src/arm9/FUN_0209ff70.c
/* Start a quest event with completion callback (mode 0) or clear its status flags (mode 1). */
#include <psz_world_fx.h>

void QuestEventObj_Dispatch(QuestEventObj *event_obj, s32 action_mode)
{
    switch (action_mode) {
    case 0:
        QuestTracker_StartEvent(QuestTracker_GetInstance(), event_obj->event_id,
                                QuestEventObj_OnComplete);
        QuestEventObj_RegisterActive(event_obj);
        break;
    case 1:
        event_obj->flags &= ~QUEST_EVENT_FLAG_ALL_MASK;
        break;
    }
}
