// FUN_0208f2b4 - readable. matched: src/arm9/FUN_0208f2b4.c
/* Resolve a quest action index and dispatch its handler when the predicate table entry exists. */
#include <psz_msg_ui.h>

int QuestAction_Dispatch(int actor_arg, int quest_id)
{
    int action_idx = QuestTracker_FindActionIdx(QuestTracker_GetInstance(), quest_id);

    if (action_idx >= 0 && action_idx < QUEST_ACTION_TABLE_COUNT && g_QuestActionPredTable[action_idx])
        return QuestAction_ExecSigned(g_QuestActionExecTable[action_idx], actor_arg, quest_id, -1, 0);
    return 0;
}
