// FUN_02093dfc - readable. matched: src/arm9/FUN_02093dfc.c
/* Queue a stage transition event with current portal spawn info and request GameState 8. */
#include <psz_msg_ui.h>

void StageTransition_StartEvent(StageTransitionCtx *ctx, s32 event_param)
{
    s32 event_rec[7];
    VecFx32 spawn_pos;
    StagePortalActor *portal_actor;

    g_PendingStageEventParam = event_param;
    QuestEventRecord_Init(event_rec);
    AreaCoord_Copy(event_rec, &ctx->curr_area);
    portal_actor = g_StagePortalActor;
    if (portal_actor) {
        vec3_copy(&spawn_pos, &portal_actor->pos);
        QuestEventRecord_SetSpawn(event_rec, &spawn_pos, portal_actor->yaw);
    }
    StoryFlags_QueueEventB(event_rec);
    AreaCoord_Copy(&ctx->prev_area, &ctx->curr_area);
    GameStateManager_RequestTransition(GameStateManager_GetInstance(), QUEST_EVENT_TRANSITION_STATE, 1);
}
