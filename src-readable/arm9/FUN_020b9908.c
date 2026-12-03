// FUN_020b9908 - readable. matched: src/arm9/FUN_020b9908.c
/* Advance an actor's multi-phase action timer (states 5..8), tick the actor, and update the 15-frame cooldown. */
#include "psz_game_v10.h"

void ActorAction_UpdatePhase(G10ActionPhaseCtrl *ctrl)
{
    if (ctrl->phase != G10_ACTION_PHASE_ACTIVE) {
        if (ctrl->phase_timer > 0) {
            --ctrl->phase_timer;
            if (ctrl->phase_timer <= 0) {
                int phase = ctrl->phase;
                if (phase >= G10_ACTION_PHASE_MIN_STEP && phase <= G10_ACTION_PHASE_MAX_STEP) {
                    G10ActionContext *ctx;
                    ctrl->phase = phase + 1;
                    phase = ctrl->phase;
                    ctx = ctrl->ctx;
                    G10_ActionSetPhase(ctx->actor, ctx->target_id, phase);
                    ctrl->phase_timer = G10_ActionGetPhaseDuration(phase);
                }
            }
        }
    } else if (ctrl->phase_timer > 0) {
        G10ActionContext *ctx = ctrl->ctx;
        G10ActionActor *actor = ctx->actor;
        if (actor->active_state == G10_ACTION_PHASE_ACTIVE) {
            void *target = G10_ActorFindById(ctx->target_id);
            if (target && !G10_ActorIsFinished(target)) {
                ctx = ctrl->ctx;
                ctx->actor->active_state = 0;
                ctrl->phase_timer = 0;
            }
        } else {
            G10_ActionEndEffect(actor, ctx->target_id, 0);
            ctx = ctrl->ctx;
            ctx->actor->active_state = 0;
            G10_ActionResetActor(ctrl->ctx->actor);
            ctrl->phase_timer = 0;
        }
    }
    G10_ActionTickActor(ctrl->ctx->actor);
    if (ctrl->cooldown_timer > 0) {
        --ctrl->cooldown_timer;
        if (ctrl->cooldown_timer <= 0)
            ctrl->ctx->cooldown_flag = 0;
    } else if (!ctrl->ctx->actor->active_state)
        ctrl->cooldown_timer = G10_ACTION_COOLDOWN_FRAMES;
}
