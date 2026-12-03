// FUN_020c6c90 - readable. matched: src/arm9/FUN_020c6c90.c
/* Start an entity orbit movement with explicit or random duration and randomized steer direction. */
#include "psz_upper_v7.h"

void OrbitCtrl_StartMove(UpperOrbitCtrl *ctrl, u32 unused_param, s32 duration)
{
    u32 target_pos[3];
    UpperOrbitOwner *owner;
    if (!OrbitCtrl_GetTargetPos(ctrl, target_pos))
        return;
    owner = ctrl->owner;
    if (!OrbitOwner_CanMove(owner->owner_state_id))
        return;
    if (duration > 0)
        ctrl->timer = duration;
    else
        ctrl->timer = Upper_RandRange(UPPER_ORBIT_MAX_DURATION);
    if (Upper_RandRange(2) == 0) {
        ctrl->direction = 1;
        OrbitMover_Steer(ctrl->owner->mover, target_pos, 1);
    } else {
        ctrl->direction = 0;
        OrbitMover_Steer(ctrl->owner->mover, target_pos, 0);
    }
}
