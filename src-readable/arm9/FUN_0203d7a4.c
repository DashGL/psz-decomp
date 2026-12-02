// FUN_0203d7a4 - readable. matched: src/arm9/FUN_0203d7a4.c
/* Invalidate the player actor's anchor ID, clear anchor flags, and return the actor. */
#include <psz_stage_ext.h>

PlayerActorExt *PlayerActor_ClearAnchor(PlayerActorExt *actor)
{
    actor->anchor_id = STAGE_EXT_SENTINEL_NONE;
    actor->anchor_flags = 0;
    return actor;
}
