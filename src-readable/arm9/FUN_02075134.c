// FUN_02075134 - readable. matched: src/arm9/FUN_02075134.c
/* Apply a remote player locomotion mode and yaw angle, transitioning between idle, walk, and run. */
#include <psz_game_v6.h>

void RemoteActor_ApplyLocomotion(G6PlayerActor *actor, s32 yaw_angle, s32 move_mode)
{
    if (Actor_IsLockedOut(actor))
        return;
    actor->remote_yaw = G6_AS_U16(yaw_angle);
    actor->remote_mode = G6_AS_U8(move_mode);
    if (move_mode == 5) {
        actor->yaw = actor->remote_yaw;
        Actor_SetIdleMode(actor, 0);
        return;
    }
    if (move_mode == 2) {
        if (!Actor_CanMoveNow(actor) || actor->action_state == 18) {
            if (!Actor_IsActionBlocked(actor)) {
                Actor_StartMoveWithYaw(actor, actor->remote_yaw);
                return;
            }
        }
    }
    move_mode = actor->remote_mode;
    if (move_mode == 1) {
        if (actor->action_state == 1)
            return;
        actor->yaw = actor->remote_yaw;
        Actor_EnterWalkState(actor);
        actor->action_state = 1;
        return;
    }
    if (move_mode == 3) {
        if (actor->action_state == 2)
            return;
        actor->yaw = actor->remote_yaw;
        Actor_EnterRunState(actor);
        actor->action_state = 2;
        return;
    }
    if (actor->action_state) {
        Actor_StartMoveWithYaw(actor, actor->remote_yaw);
        actor->action_state = 0;
    }
}
