// FUN_02099358 - readable. matched: src/arm9/FUN_02099358.c
/* Step a delayed NPC follow task, issue its movement command on countdown expiry, and pick the next wait state. */
#include <psz_ui_v6.h>

void NpcTaskFollow_StepDelayAndPickNext(NpcFollowTask *task)
{
    VecFx32 dest_pos;
    NpcFollowOwner *owner;

    if (task->phase == 0) {
        --task->delay_ticks;
        if (task->delay_ticks <= 0) {
            task->delay_ticks = 0;
            if (UiV6_NpcFollowResolveDest(task, &dest_pos) == 1) {
                owner = task->owner;
                UiV6_NpcMoveTowardDest(owner->move_ctrl, task->target_info, &dest_pos, owner->move_speed);
            } else {
                owner = task->owner;
                UiV6_NpcMoveFallback(owner->move_ctrl, task->target_info, owner->move_speed, 0);
            }
            task->phase = 1;
        }
    } else {
        owner = task->owner;
        UiV6_NpcMoveTick(owner->move_ctrl);
        owner = task->owner;
        if (!owner->move_ctrl->busy_flag) {
            s32 roll;
            owner->active_flag = 0;
            roll = UiV6_RandomBoundedInt(NPC_FOLLOW_RAND_RANGE);
            switch (roll) {
            case 1:
                roll = UiV6_RandomBoundedInt(NPC_FOLLOW_WAIT_SHORT_RANGE);
                owner = task->owner;
                owner->next_state = NPC_FOLLOW_WAIT_SHORT_STATE;
                owner->next_delay = roll;
                break;
            case 2:
                roll = UiV6_RandomBoundedInt(NPC_FOLLOW_WAIT_LONG_RANGE);
                owner = task->owner;
                owner->next_state = NPC_FOLLOW_WAIT_LONG_STATE;
                owner->next_delay = roll;
                break;
            }
        }
    }
}
