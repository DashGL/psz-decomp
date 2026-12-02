// FUN_020362ec - readable. matched: src/arm9/FUN_020362ec.c
/* Compute the yaw angle toward a party member's position and store movement speed and duration. */
#include <psz_stage_v4.h>

void StageAimMover_OrientToTarget(StageAimMoverV4 *mover, s32 member_id, u32 move_speed, u32 move_dur)
{
    VecFx32 goal;
    if (PartyMgr_GetMemberPosV4(member_id, &goal)) {
        VecFx32 start_pos = mover->origin;
        VecFx32 dir;
        u32 yaw_val;
        VecFx32_SubV4(&dir, &start_pos, &goal);
        VecFx32_NormalizeSafeV4(&dir);
        yaw_val = FX_AcosIdxV4(dir.z);
        if (dir.x < 0)
            yaw_val = (STAGE_FULL_ANGLE_YAW - yaw_val) & STAGE_ANGLE_MASK;
        mover->yaw = yaw_val;
        mover->speed = move_speed;
        mover->duration = move_dur;
    }
}
