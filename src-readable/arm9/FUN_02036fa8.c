// FUN_02036fa8 - readable. matched: src/arm9/FUN_02036fa8.c
/* Set a stage actor's yaw angle from a 3D direction vector's X and Z components. */
#include <psz_stage_v2.h>

void StageActor_SetYawFromVec(StageActorV2 *actor, const VecFx32 *dir_vec)
{
    actor->yaw = FxMath_Atan2Yaw(dir_vec->x, dir_vec->z);
}
