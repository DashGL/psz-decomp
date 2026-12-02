// FUN_02093ebc - readable. matched: src/arm9/FUN_02093ebc.c
/* Handle a field area exit by trying quest exit rules or requesting a return to field play state. */
#include <psz_ui_v4.h>

void QuestRoute_HandleAreaExit(void)
{
    QuestExitDesc exit_desc;
    void *extra_data;

    if (!g_QuestExitBlockedFlag) {
        if (QuestMgr_IsActive(QuestMgr_GetInstance())) {
            QuestExit_ReadCurrent(&exit_desc);
            if (QuestExit_IsValid(&exit_desc)) {
                extra_data = QuestExit_GetExtraData(&exit_desc);
                if (!QuestRoute_TriggerRuleEvent(QUEST_RULE_KIND_EVENT_B, exit_desc.coord.stage_idx, &exit_desc, 1, extra_data)
                    && !QuestRoute_TriggerRuleEvent(QUEST_RULE_KIND_FALLBACK, exit_desc.coord.stage_idx, &exit_desc, 1, extra_data)) {
                    QuestExit_Commit(&exit_desc);
                    GameStateManager_RequestTransition(GameStateManager_GetInstance(), QUEST_ROUTE_TRANSITION_STATE, 1);
                }
            }
        }
    } else
        GameStateManager_RequestTransition(GameStateManager_GetInstance(), QUEST_ROUTE_TRANSITION_STATE, 1);
}
