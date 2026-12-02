// FUN_02093c5c - readable. matched: src/arm9/FUN_02093c5c.c
/* Validate a room transition index and trigger either a quest route event or direct room change. */
#include <psz_ui_v4.h>

s32 QuestRoute_EnterRoom(QuestRouteCtrl *route_ctrl, s32 room_idx)
{
    NetActionDesc route_desc;

    QuestRoute_BuildDesc(&route_desc, route_ctrl, room_idx);
    if (!QuestRoute_ValidateDesc(&route_desc))
        return 0;
    QuestCoord_Copy(&route_ctrl->target_coord, &route_ctrl->current_coord);
    route_ctrl->target_coord.room_idx = room_idx;
    if (QuestRoute_DispatchTransition(&route_ctrl->target_coord, 1))
        return 1;
    if (g_StageTransitionMgr) {
        StageTrans_TriggerRoom(g_StageTransitionMgr);
        return 1;
    }
    return 0;
}
