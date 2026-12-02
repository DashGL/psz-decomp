// FUN_02077bcc - readable. matched: src/arm9/FUN_02077bcc.c
/* Save any active quest flow ID for later resumption and transition the tracker to idle flow 0. */
#include <psz_gameplay_v3.h>

void QuestTracker_SuspendFlow(QuestTrackerObj *tracker)
{
    u32 flow_id = tracker->bank_data.flow.active_flow_id;
    if (flow_id)
        tracker->saved_flow_id = flow_id;
    Gp3_QuestTrackerSetFlow(tracker, 0, 0, 0);
}
