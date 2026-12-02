// FUN_0209ffa0 - readable. matched: src/arm9/FUN_0209ffa0.c
/* Register an active QuestEventObj in the global slot if empty and clear its completed bit. */
#include <psz_world_fx.h>

void QuestEventObj_RegisterActive(QuestEventObj *event_obj)
{
    if (!*g_ActiveQuestEvent && event_obj) {
        *g_ActiveQuestEvent = event_obj;
        event_obj->flags &= ~QUEST_EVENT_FLAG_COMPLETED;
    }
}
