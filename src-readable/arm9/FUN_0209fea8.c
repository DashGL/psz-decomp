// FUN_0209fea8 - readable. matched: src/arm9/FUN_0209fea8.c
/* Evaluate one of four QuestEventObj condition modes (0/3 embedded triggers, 1 ready, 2 done). */
#include <psz_net_ext.h>

s32 QuestEventObj_CheckCondition(QuestEventObjExt *event_obj, u32 cond_mode)
{
    switch (cond_mode) {
    case 0:
        if (StageTrigger_IsActive(&event_obj->trigger_a))
            return 1;
        break;
    case 1:
        if ((event_obj->status_flags & QUEST_EVENT_FLAG_READY)
            && !(event_obj->status_flags & QUEST_EVENT_FLAG_DONE))
            return 1;
        break;
    case 2:
        if (event_obj->status_flags & QUEST_EVENT_FLAG_DONE)
            return 1;
        break;
    case 3:
        if (StageTrigger_IsActive(&event_obj->trigger_b))
            return 1;
        break;
    }
    return 0;
}
