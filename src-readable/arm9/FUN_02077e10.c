// FUN_02077e10 - readable. matched: src/arm9/FUN_02077e10.c
/* Set the quest tracker event-pending flag. */
#include <psz_quest_data.h>

void QuestTracker_SetEventPending(QuestTracker *tracker)
{
    tracker->event_pending = 1;
}
