// FUN_0209ffbc - readable. matched: src/arm9/FUN_0209ffbc.c
/* Mark the registered QuestEventObj completed (bit 1) and clear the global slot. */
#include <psz_world_fx.h>

void QuestEventObj_OnComplete(void)
{
    QuestEventObj *active_evt = *g_ActiveQuestEvent;

    if (active_evt) {
        active_evt->flags |= QUEST_EVENT_FLAG_COMPLETED;
        *g_ActiveQuestEvent = 0;
    }
}
