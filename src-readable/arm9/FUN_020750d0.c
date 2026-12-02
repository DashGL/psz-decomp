// FUN_020750d0 - readable. matched: src/arm9/FUN_020750d0.c
/* Direct a field actor toward a target world position unless dead, locked, or action-blocked. */
#include <psz_gameplay_v4.h>

void FieldActor_MoveTowardPos(FieldActorMover *actor, VecFx32 *target_pos)
{
    VecFx32 dest_copy;
    s32 heading;
    s32 move_speed;

    vec3_copy(&dest_copy, target_pos);
    heading = Gp4_ActorCalcHeading(actor, &dest_copy);
    move_speed = Gp4_ActorGetMoveSpeed(actor);
    Gp4_Vec3Assign(&actor->dest_pos, target_pos);
    {
        s32 cur_state = actor->action_state;
        if (cur_state != FIELD_ACTOR_STATE_DEAD && cur_state != FIELD_ACTOR_STATE_LOCKED
            && !Gp4_ActorIsActionLocked(actor))
            Gp4_ActorStartWalk(actor, heading, move_speed);
    }
}
