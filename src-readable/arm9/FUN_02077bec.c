// FUN_02077bec - readable. matched: src/arm9/FUN_02077bec.c
/* Restore a previously suspended quest flow ID when the active flow slot is idle. */
#include <psz_gameplay_v3.h>

void QuestTracker_ResumeFlow(QuestTrackerObj *tracker)
{
    u32 saved = tracker->saved_flow_id;
    if (saved && tracker->bank_data.flow.active_flow_id == 0) {
        Gp3_QuestTrackerSetFlow(tracker, saved, 0, 0);
        tracker->saved_flow_id = 0;
    }
}
