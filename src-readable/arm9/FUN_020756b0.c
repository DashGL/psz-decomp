// FUN_020756b0 - readable. matched: src/arm9/FUN_020756b0.c
//
// Steers a field actor toward its target waypoint with piecewise fixed-point
// speed modulation, transitioning to the configured arrival action once within
// threshold distance.

#include "psz_arm9_final_c.h"

#pragma opt_propagation off

#ifdef __cplusplus
extern "C" {
#endif

void FC_ActorStepTowardTarget(FcMoveActor *actor)
{
    VecFx32 current, target, diff;
    u16 angle;
    FcFix12 speed, distance, threshold, factor;
    FcFix12 part1, low_delta, ratio1;
    FcFix12 part2, high_delta, ratio2, excess, span;

    if (FC_ActorIsImmobilized(actor))
        return;
    vec3_copy(&current, &actor->pos);
    vec3_copy(&target, &actor->target_pos);
    angle = FC_ActorAngleToTarget(actor, &target);
    speed.v = FC_ActorGetWalkSpeed(actor);

    if (!(FC_MoveCurveGuards[6] & 1)) {
        FC_MoveCurveTable[6].v = 4506;
        FC_MoveCurveGuards[6] |= 1;
    }
    diff.x = target.x - current.x;
    diff.y = target.y - current.y;
    diff.z = target.z - current.z;
    distance.v = FC_Vec3Length(&diff);
    FC_Fix12Mul(&threshold, &speed, &FC_MoveCurveTable[6]);

    if (distance >= threshold) {
        if (!(FC_MoveCurveGuards[5] & 1)) { FC_MoveCurveTable[5].v = 819; FC_MoveCurveGuards[5] |= 1; }
        if (!(FC_MoveCurveGuards[4] & 1)) { FC_MoveCurveTable[4].v = 6144; FC_MoveCurveGuards[4] |= 1; }
        if (!(FC_MoveCurveGuards[3] & 1)) { FC_MoveCurveTable[3].v = 4096; FC_MoveCurveGuards[3] |= 1; }
        if (!(FC_MoveCurveGuards[2] & 1)) { FC_MoveCurveTable[2].v = 6144; FC_MoveCurveGuards[2] |= 1; }
        if (!(FC_MoveCurveGuards[1] & 1)) { FC_MoveCurveTable[1].v = 8192; FC_MoveCurveGuards[1] |= 1; }
        if (!(FC_MoveCurveGuards[0] & 1)) { FC_MoveCurveTable[0].v = 40960; FC_MoveCurveGuards[0] |= 1; }

        if (distance < FC_MoveCurveTable[2]) {
            low_delta.v = FC_MoveCurveTable[3].v - FC_MoveCurveTable[5].v;
            FC_Fix12Div(&ratio1, &distance, &FC_MoveCurveTable[2]);
            FC_Fix12Mul(&part1, &low_delta, &ratio1);
            factor.v = FC_MoveCurveTable[5].v + part1.v;
        } else if (distance > FC_MoveCurveTable[1]) {
            if (distance < FC_MoveCurveTable[0]) {
                span.v = FC_MoveCurveTable[0].sub(FC_MoveCurveTable[1].v);
                excess.v = distance.sub(FC_MoveCurveTable[1].v);
                high_delta.v = FC_MoveCurveTable[4].v - FC_MoveCurveTable[3].v;
                FC_Fix12Div(&ratio2, &excess, &span);
                FC_Fix12Mul(&part2, &high_delta, &ratio2);
                factor.v = FC_MoveCurveTable[3].v + part2.v;
            } else
                factor.v = FC_MoveCurveTable[4].v;
        } else
            factor.v = FC_MoveCurveTable[3].v;
        actor->move_speed = fc_fix12_mul(speed, factor).v;
        actor->move_yaw = angle;
        FC_ActorMoveWalk(actor, actor->move_yaw, fc_fix12_mul(speed, factor).v);
    } else {
        actor->move_yaw = angle;
        actor->target_yaw = angle;
        actor->yaw = angle;
        switch (actor->arrival_mode) {
        case 1:
            FC_ActorEnterArrivalA(actor);
            actor->action_state = 1;
            break;
        case 3:
            FC_ActorEnterArrivalB(actor);
            actor->action_state = 2;
            break;
        default:
            FC_ActorSetFacingYaw(actor, actor->target_yaw);
            actor->action_state = 0;
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
