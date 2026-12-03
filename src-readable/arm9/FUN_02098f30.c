// FUN_02098f30 - readable. matched: src/arm9/FUN_02098f30.c
/* Update an enemy's pursuit intercept step toward the player, transitioning to a randomized pause when close enough. */
#include "psz_game_v10.h"

void ActorAI_UpdatePursuitStep(G10AiMoveCtrl *ctrl)
{
    G10AiTargetActor *target;
    G10AiSubCtx *ctx;
    VecFx32 pos, velocity, offset, move_goal;
    int sin_idx, speed;
    u32 delay;

    if (ctrl->pursuit_stage >= 2)
        return;
    target = G10_PlayerGetTargetActor();
    if (!target)
        return;
    {
        VecFx32 *src_pos = &target->pos;
        pos.x = src_pos->x;
        pos.y = src_pos->y;
        pos.z = src_pos->z;
    }
    sin_idx = 2 * (G10_AS_INT(target->angle) >> 4);
    velocity.x = G10_SinCosTable[sin_idx];
    velocity.y = 0;
    velocity.z = G10_SinCosTable[sin_idx + 1];
    speed = G10_ActorGetMoveSpeed(target);
    velocity.x = G10_FX_MUL_ROUND(velocity.x, speed);
    velocity.y = G10_FX_MUL_ROUND(velocity.y, speed);
    velocity.z = G10_FX_MUL_ROUND(velocity.z, speed);
    offset = G10_DefaultOffsetUnk;
    G10_AiMgrGetTargetOffset(G10_AiMgrGetInstance(), &offset, ctrl->ctx->entity_idx, &G10_DefaultOffsetUnk, 0);
    G10_ActorPlanIntercept(ctrl->ctx->actor, &move_goal, &ctrl->move_timer, &pos, &velocity, &offset, G10_AI_PURSUIT_MAX_DIST);
    if (ctrl->move_timer >= G10_PursuitThresholdTbl[ctrl->pursuit_stage]) {
        G10_ActorSetMoveTarget(ctrl->ctx->actor, &move_goal);
        ctrl->pursuit_stage = 1;
    } else {
        G10_ActionResetActor(ctrl->ctx->actor);
        ctrl->move_timer = 0;
        ctrl->ctx->idle_flag = 0;
        G10_LcgState64[0] = G10_LcgState64[1] * G10_LcgState64[0] + G10_LcgState64[2];
        delay = G10_AS_U32(G10_Mul64Helper(G10_LcgState64[0] >> 32, G10_AI_PURSUIT_DELAY_MOD) >> 32);
        ctx = ctrl->ctx;
        ctx->next_ai_state = G10_AI_PURSUIT_NEXT_STATE;
        ctx->next_ai_delay = delay;
    }
}
