// FUN_02077db0 - readable. matched: src/arm9/FUN_02077db0.c
/* Store quest fade parameters and request flow state 15 when not already pending. */
#include <psz_gameplay_v3.h>

void QuestTracker_SetFadeParams(QuestTrackerObj *tracker, u32 fade_a, u32 fade_b)
{
    tracker->fade_param_a = fade_a;
    tracker->fade_param_b = fade_b;
    if (Gp3_NetFlowGetInstance()->next_mode != QUEST_FADE_FLOW_ID)
        Gp3_NetFlowRequest(Gp3_NetFlowGetInstance(), QUEST_FADE_FLOW_ID, QUEST_FADE_FLOW_ARG);
}
