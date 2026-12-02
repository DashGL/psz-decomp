// FUN_020370b8 - readable. matched: src/arm9/FUN_020370b8.c
/* Compute the offset vector from a stage actor's position to a queried target position. */
#include <psz_stage_v2.h>

s32 StageActor_GetDeltaToTarget(StageActorV2 *actor, void *target, VecFx32 *out_delta)
{
    VecFx32 target_pos;
    VecFx32 diff_vec;
    if (!StageTarget_GetPos(target, &target_pos))
        return 0;
    Vec3Fx32_Sub(&diff_vec, &target_pos, &actor->pos);
    *out_delta = diff_vec;
    return 1;
}
