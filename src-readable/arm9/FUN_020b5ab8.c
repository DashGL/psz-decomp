// FUN_020b5ab8 - readable. matched: src/arm9/FUN_020b5ab8.c
/* Set the visibility flag bit on the actor when its actor ID matches target_id. */
#include <psz_engine_v2.h>

void ActorObj_SetVisibilityFlag(void *ctx, u32 target_id, ActorFlagObj *actor)
{
    if (actor && target_id == actor->actor_id)
        actor->flags |= ACTOR_FLAG_VISIBLE_BIT;
}
