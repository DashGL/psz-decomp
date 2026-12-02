// FUN_0203e530 - readable. matched: src/arm9/FUN_0203e530.c
/* Set the player actor's ready flag at +0xe24 to 1 and return the actor. */
#include <psz_stage_ext.h>

PlayerActorExt *PlayerActor_MarkReady(PlayerActorExt *actor)
{
    actor->ready_flag = 1;
    return actor;
}
