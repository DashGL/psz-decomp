// FUN_02077958 - readable. matched: src/arm9/FUN_02077958.c
/* Lazily allocate and construct the global QuestTracker instance if not already present. */
#include <psz_gameplay_v3.h>

void QuestTracker_CreateGlobal(void)
{
    if (!g_QuestTracker) {
        QuestTrackerObj *tracker = psz_new(sizeof(QuestTrackerObj));
        if (tracker)
            tracker = Gp3_QuestTrackerCtor(tracker);
        g_QuestTracker = tracker;
    }
}
