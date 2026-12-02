// FUN_02099228 - readable. matched: src/arm9/FUN_02099228.c
/* Decrement an NPC wait task's remaining tick count and clear the owner's active flag upon expiration. */
#include <psz_ui_v5.h>

void NpcTaskWait_Tick(NpcTaskWait *wait_task)
{
    NpcTaskWaitOwner *task_owner;

    if (!NpcTaskWait_IsActive(wait_task)) {
        task_owner = wait_task->owner;
        task_owner->active_flag = 0;
        return;
    }
    {
        s32 next_ticks = wait_task->remaining_ticks - 1;
        wait_task->remaining_ticks = next_ticks;
        if (next_ticks > 0) {
            task_owner = wait_task->owner;
            NpcMoveCtrl_AdvanceWait(task_owner->move_ctrl);
            return;
        }
    }
    task_owner = wait_task->owner;
    task_owner->active_flag = 0;
}
