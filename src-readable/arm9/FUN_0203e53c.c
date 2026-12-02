// FUN_0203e53c - readable. matched: src/arm9/FUN_0203e53c.c
/* Clear the player's sub-lock flag bit (32) and auxiliary active bit (8), returning the actor. */
#include <psz_stage_ext.h>

PlayerActorExt *PlayerActor_ClearSubAuxFlags(PlayerActorExt *actor)
{
    actor->flags &= ~PLAYER_FLAG_SUB_LOCK;
    actor->aux_flags &= ~PLAYER_AUX_FLAG_ACTIVE;
    return actor;
}
