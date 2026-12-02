// FUN_0203cfb4 - readable. matched: src/arm9/FUN_0203cfb4.c
/* Copy the player actor's embedded anchor vector into the caller's output vector. */
#include <psz_stage_v4.h>

void PlayerActor_CopyAnchorVec(VecFx32 *out_vec, const PlayerActorV4 *actor)
{
    *out_vec = actor->anchor_vec;
}
