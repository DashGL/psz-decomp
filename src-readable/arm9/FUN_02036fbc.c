// FUN_02036fbc - readable. matched: src/arm9/FUN_02036fbc.c
/* Steer a stage actor's yaw smoothly toward a target direction, avoiding 180-degree deadlocks. */
#include <psz_stage_v5.h>

void StageActor_SteerTowardDirV5(StageActorV5 *actor, VecFx32 *target_dir)
{
    VecFx32 heading;
    VecFx32 blended;

    if (StageActor_GetHeadingVecV5(actor, &heading)) {
        VecFx32_AddV5(&blended, target_dir, &heading);
        if (STAGE_V5_VEC_EQ(blended, g_StageZeroVecV5)) {
            VecFx32 nudged = heading;
            VecFx32_RotateYawV5(&nudged, STAGE_STEER_SMALL_STEP);
            blended = nudged;
        } else {
            u16 cur_yaw = actor->yaw;
            u32 delta_yaw = STAGE_V5_U16(cur_yaw - Arm_Atan2YawV5(target_dir->x, target_dir->z));
            if (delta_yaw > STAGE_STEER_HALF_MIN && delta_yaw < STAGE_STEER_HALF_CIRCLE) {
                VecFx32 turn_left = heading;
                VecFx32_RotateYawV5(&turn_left, STAGE_STEER_NEG_STEP);
                blended = turn_left;
            } else if (delta_yaw >= STAGE_STEER_HALF_CIRCLE && delta_yaw < STAGE_STEER_HALF_MAX) {
                VecFx32 turn_right = heading;
                VecFx32_RotateYawV5(&turn_right, STAGE_STEER_SMALL_STEP);
                blended = turn_right;
            }
        }
        VecFx32_NormalizeXZV5(&blended);
        actor->yaw = Arm_Atan2YawV5(blended.x, blended.z);
    }
}
