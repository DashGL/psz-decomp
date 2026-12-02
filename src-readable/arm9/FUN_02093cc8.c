// FUN_02093cc8 - readable. matched: src/arm9/FUN_02093cc8.c
/* Validate a stage transition index against the quest rule table and initiate the stage transition. */
#include <psz_ui_v4.h>

s32 QuestRoute_EnterStage(QuestRouteCtrl *route_ctrl, s32 stage_idx, s32 trans_opt)
{
    QuestRuleTable *rule_tbl = QuestMgr_GetRuleTable(QuestMgr_GetInstance());

    if (rule_tbl) {
        s32 stage_limit = QuestRuleTable_GetStageCount(rule_tbl);

        if (stage_idx > 0 && stage_idx < stage_limit) {
            QuestCoord_Copy(&route_ctrl->target_coord, &route_ctrl->current_coord);
            route_ctrl->target_coord.stage_idx = stage_idx;
            route_ctrl->target_coord.room_idx = 0;
            if (QuestRoute_DispatchTransition(&route_ctrl->target_coord, 0))
                return 1;
            if (g_StageTransitionMgr) {
                StageTrans_TriggerStage(g_StageTransitionMgr, trans_opt);
                return 1;
            }
        }
    }
    return 0;
}
