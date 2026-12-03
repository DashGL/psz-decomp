// FUN_020c66d8 - readable. matched: src/arm9/FUN_020c66d8.c
/* Tick an idle wandering actor, choosing a weighted random move/turn/face action when idle and checking bounds. */
#include "psz_game_v10.h"

void ActorAI_UpdateIdleWander(G10WanderCtrl *ctrl)
{
    G10_ActionTickActor(ctrl->ctx->actor);
    if (ctrl->wait_timer > 0)
        ctrl->wait_timer -= 1;
    if (!ctrl->wait_timer || !ctrl->ctx->actor->action_state) {
        u32 roll = G10_RandRange(G10_WANDER_WEIGHT_ROLL);
        int choice = 2;
        u16 yaw;

        while (choice > 0 && roll >= G10_WanderWeights[choice]) {
            roll -= G10_WanderWeights[choice];
            choice--;
        }
        yaw = G10_AS_U16(G10_RandRange(G10_WANDER_ANGLE_RANGE));
        switch (choice) {
        case 1: {
            int dir_vec[3];
            dir_vec[0] = 0;
            dir_vec[1] = 0;
            dir_vec[2] = G10_WANDER_UNIT_Z;
            G10_VecRotateY(dir_vec, yaw);
            {
                G10WanderCmd cmd = { 0x1, 0x0 };
                G10_ActorStartMove(ctrl->ctx->actor, &cmd, dir_vec, ctrl->ctx->move_param);
            }
            ctrl->wait_timer = -1;
            break;
        }
        case 2: {
            int dir_vec[3];
            dir_vec[0] = 0;
            dir_vec[1] = 0;
            dir_vec[2] = G10_WANDER_UNIT_Z;
            G10_VecRotateY(dir_vec, yaw);
            G10_ActorStartTurn(ctrl->ctx->actor, dir_vec);
            ctrl->wait_timer = -1;
            break;
        }
        default:
            G10_ActorSetFacing(ctrl->ctx->actor, yaw);
            ctrl->wait_timer = G10_RandRange(G10_WANDER_WAIT_MAX);
            break;
        }
    }
    if (!G10_AreaCheckInBounds(&ctrl->ctx->owner->check_origin, ctrl->ctx->actor->entity_id, 8)) {
        ctrl->ctx->idle_flag = 0;
        ctrl->ctx->state_flags |= G10_WANDER_FLAG_ALERT;
    }
}
