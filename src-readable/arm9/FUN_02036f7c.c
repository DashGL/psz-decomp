// FUN_02036f7c - readable. matched: src/arm9/FUN_02036f7c.c
/* Compute the unit forward vector rotated by the stage actor's current yaw angle. */
#include <psz_stage_v2.h>

s32 StageActor_GetForwardVec(StageActorV2 *actor, VecFx32 *out_dir)
{
    VecFx32 unit_fwd;
    u32 yaw_angle = actor->yaw;
    unit_fwd.x = 0;
    unit_fwd.y = 0;
    unit_fwd.z = FX32_ONE;
    VecFx32_RotateYaw(&unit_fwd, yaw_angle);
    *out_dir = unit_fwd;
    return 1;
}
