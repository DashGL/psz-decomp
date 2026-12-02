// FUN_02079308 - readable. matched: src/arm9/FUN_02079308.c
/* Commit the pending quest transition by requesting the appropriate top-level game state. */
#include <psz_quest_data.h>

void QuestTransition_Commit(int notify_net)
{
    int target_state;

    if (notify_net == 1)
        NetMgr_NotifyTransition(0, 2, 1);
    target_state = QUEST_TRANSITION_STATE_NONE;
    if (g_QuestTransition.next_quest_id != QUEST_TRANSITION_NONE)
        target_state = QUEST_TRANSITION_STATE_NEXT;
    GameStateManager_RequestTransition(GameStateManager_GetInstance(), target_state, 1);
}
