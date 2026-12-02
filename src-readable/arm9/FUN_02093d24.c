// FUN_02093d24 - readable. matched: src/arm9/FUN_02093d24.c
/* Copy a validated quest coordinate into the route controller and dispatch its transition handler. */
#include <psz_ui_v4.h>

s32 QuestRoute_ApplyCoord(QuestRouteCtrl *route_ctrl, const QuestCoord *next_coord, s32 is_enabled)
{
    if (QuestCoord_IsValid(next_coord)) {
        QuestCoord_Copy(&route_ctrl->target_coord, next_coord);
        if (!QuestRoute_DispatchTransition(&route_ctrl->target_coord, QuestCoord_Differs(&route_ctrl->current_coord, &route_ctrl->target_coord))) {
            void *trans_mgr = g_StageTransitionMgr;

            if (trans_mgr) {
                if (is_enabled)
                    StageTrans_TriggerEnabled(trans_mgr);
                else
                    StageTrans_TriggerDisabled(trans_mgr);
            }
        }
        return 1;
    }
    return 0;
}
