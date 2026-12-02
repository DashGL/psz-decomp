// FUN_02077e9c - readable. matched: src/arm9/FUN_02077e9c.c
/* Track local player death timer and trigger the quest scene down-state transition when ready. */
#include <psz_gameplay_v2.h>

void QuestTracker_UpdateDownFlow(QuestDownTracker *tracker)
{
    QuestFlowState *flow_state = Gp2_QuestFlowGetInstance();
    QuestLocalPlayer *local_player = g_QuestLocalPlayer;
    if (local_player) {
        if (!Gp2_PlayerIsDead(local_player))
            tracker->down_pending = 0;
        else if (flow_state->curr_state != QUEST_FLOW_STATE_LOCK_A &&
                 flow_state->curr_state != QUEST_FLOW_STATE_DOWN &&
                 flow_state->prev_state != QUEST_FLOW_STATE_LOCK_A &&
                 flow_state->prev_state != QUEST_FLOW_STATE_DOWN &&
                 GP2_ENUM_FALSE_TEST(local_player->down_timer <= QUEST_DOWN_TIMER_THRESHOLD))
            tracker->down_pending = 1;
    }
    if (tracker->down_pending && tracker->down_enabled && !Gp2_ScreenFadeIsActive() &&
        flow_state->curr_state != QUEST_FLOW_STATE_DOWN &&
        Gp2_QuestFlowRequestState(flow_state, QUEST_FLOW_STATE_DOWN, 1))
        tracker->down_pending = 0;
}
