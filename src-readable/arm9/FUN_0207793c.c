// FUN_0207793c - readable. matched: src/arm9/FUN_0207793c.c
/* Delete the global QuestTracker instance and clear its global pointer. */
#include <psz_gameplay_v3.h>

void QuestTracker_DestroyGlobal(void)
{
    QuestTrackerObj *tracker = g_QuestTracker;
    GP3_SAFE_DELETE(tracker, psz_delete(tracker), g_QuestTracker = 0);
}
