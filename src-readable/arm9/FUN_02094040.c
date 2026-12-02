// FUN_02094040 - readable. matched: src/arm9/FUN_02094040.c
/* Request a transition to the cutscene state, configure the warp pose, and activate the event ID. */
#include <psz_ui_v6.h>

s32 QuestRoute_TriggerCutsceneTransition(s32 event_id, s32 area_id, s32 use_extra, s32 use_player_pose, s32 extra_arg, QuestWarpPoint *warp_point)
{
    QuestWarpSpawnDesc spawn_desc;
    VecFx32 player_pos;

    if (event_id < 0)
        return 0;
    if (!GameStateManager_RequestTransition(GameStateManager_GetInstance(), QUEST_CUTSCENE_STATE_ID, 1))
        return 0;
    UiV6_WarpDescInit(&spawn_desc);
    UiV6_WarpDescSetArea(&spawn_desc, area_id);
    if (warp_point)
        UiV6_WarpDescSetPose(&spawn_desc, warp_point, warp_point->yaw);
    else if (use_player_pose) {
        FieldPlayerActor *player = g_ActiveFieldPlayer;
        if (player) {
            vec3_copy(&player_pos, &player->pos);
            UiV6_WarpDescSetPose(&spawn_desc, &player_pos, player->yaw);
        }
    }
    if (use_extra)
        spawn_desc.extra_arg = extra_arg;
    UiV6_WarpDescSubmit(&spawn_desc);
    g_QuestTransitionFlags |= QUEST_CUTSCENE_FLAG_ACTIVE;
    UiV6_CutsceneSetEventId(event_id);
    UiV6_CutsceneSetActive(1);
    return 1;
}
