// FUN_0203d364 - readable. matched: src/arm9/FUN_0203d364.c
/* Copy the player actor's anchor position vector if an anchor is active and return 1. */
#include <psz_stage_ext.h>

s32 PlayerActor_GetAnchorPos(PlayerActorExt *actor, VecFx32 *out_pos)
{
    if (PlayerActor_HasAnchor(actor) == 1) {
        StageExt_VecFx32Assign(out_pos, &actor->anchor_pos);
        return 1;
    }
    return 0;
}
