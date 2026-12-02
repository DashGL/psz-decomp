// FUN_020b5aec - readable. matched: src/arm9/FUN_020b5aec.c
/* Clear the visibility flag bit on the actor when its actor ID matches target_id. */
#include <psz_engine_v2.h>

void ActorObj_ClearVisibilityFlag(void *ctx, u32 target_id, ActorFlagObj *actor)
{
    if (actor && target_id == actor->actor_id)
        actor->flags &= ACTOR_FLAG_VISIBLE_CLEAR_MASK;
}
