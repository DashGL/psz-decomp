// FUN_02098ae8 - readable. matched: src/arm9/FUN_02098ae8.c
/* Turn the requested party actor toward target_pos, commit its yaw, and transition the request to facing state. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PartyCommand_FaceTargetPos(G8PartyCmdRequest *req, const VecFx32 *target_pos)
{
    VecFx32 delta;
    VecFx32 actor_pos;
    G8FacingActor *actor = G8_AS_FACING_ACTOR(G8PartyActor_FindById(req->actor_id));
    if (actor && !G8ActionActor_IsLocked(actor) && actor->can_face_target()) {
        vec3_copy(&actor_pos, &actor->pos);
        G8Vec3_Sub(&delta, target_pos, &actor_pos);
        u16 heading = G8Math_Atan2(delta.x, delta.z);
        actor->current_yaw = heading;
        actor->target_yaw = heading;
        G8FacingActor_CommitYaw(actor);
        req->cmd_state = G8_PARTY_CMD_STATE_FACING;
    }
}

#ifdef __cplusplus
}
#endif
