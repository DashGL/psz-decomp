// FUN_020c67d8 - readable. matched: src/arm9/FUN_020c67d8.c
/* Update an actor's lead-intercept movement toward the current target, recomputing heading when its timer expires. */
#include "psz_game_v10.h"

void ActorAI_UpdateInterceptTarget(G10AiMoveCtrl *ctrl)
{
    ctrl->move_timer -= 1;
    if (ctrl->move_timer > 0)
        G10_ActionTickActor(ctrl->ctx->actor);
    else {
        G10AiTargetActor *target = G10_PlayerGetTargetActor();
        if (target) {
            VecFx32 pos, velocity, offset, move_goal;
            int sin_idx, speed;
            VecFx32 *src_pos = &target->pos;

            pos.x = target->pos.x;
            pos.y = src_pos->y;
            pos.z = src_pos->z;
            sin_idx = (target->angle >> 4) * 2;
            velocity.x = G10_SinCosTableDat[sin_idx];
            velocity.y = 0;
            velocity.z = G10_SinCosTableDat[sin_idx + 1];
            speed = G10_ActorGetMoveSpeed(target);
            velocity.x = G10_FX_MUL_ROUND(velocity.x, speed);
            velocity.y = G10_FX_MUL_ROUND(velocity.y, speed);
            velocity.z = G10_FX_MUL_ROUND(velocity.z, speed);
            offset = G10_DefaultOffsetDat;
            G10_AiMgrGetTargetOffset(G10_AiMgrGetInstance(), &offset, ctrl->ctx->entity_idx, &G10_DefaultOffsetDat, 0);
            G10_ActorPlanIntercept(ctrl->ctx->actor, &move_goal, &ctrl->move_timer, &pos, &velocity, &offset, G10_AI_INTERCEPT_MAX_DIST);
            if (ctrl->move_timer >= 2)
                G10_ActorSetMoveTarget(ctrl->ctx->actor, &move_goal);
            else {
                G10_ActionResetActor(ctrl->ctx->actor);
                ctrl->move_timer = G10_AI_INTERCEPT_RETRY_FRAMES;
            }
        }
    }
    if (!G10_AreaCheckInBounds(&ctrl->ctx->owner->check_origin, ctrl->ctx->actor->entity_id, 7)) {
        ctrl->ctx->idle_flag = 0;
        ctrl->ctx->state_flags |= G10_WANDER_FLAG_ALERT;
    }
}
