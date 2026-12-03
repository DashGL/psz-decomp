// FUN_020c6ce8 - readable. matched: src/arm9/FUN_020c6ce8.c
/* Tick an entity orbit movement timer, steering while active and clearing flags on completion. */
#include "psz_upper_v7.h"

void OrbitCtrl_TickMove(UpperOrbitCtrl *ctrl)
{
    s32 target_pos[3];
    if (!OrbitCtrl_GetTargetPos(ctrl, target_pos)) {
        ctrl->owner->mode_active = 0;
        ctrl->owner->mover->active_flag = 0;
    } else if (OrbitMover_IsDone(ctrl->owner->mover, 0)) {
        ctrl->owner->mode_active = 0;
        ctrl->owner->mover->active_flag = 0;
    } else {
        ctrl->timer--;
        if (ctrl->timer > 0) {
            if (ctrl->direction > 0)
                OrbitMover_Steer(ctrl->owner->mover, target_pos, 1);
            else
                OrbitMover_Steer(ctrl->owner->mover, target_pos, 0);
        } else {
            ctrl->owner->mode_active = 0;
            ctrl->owner->mover->active_flag = 0;
        }
    }
}
