// FUN_0209f414 - readable. matched: src/arm9/FUN_0209f414.c
/* Update an NPC follow task's movement goal from the local player's trail ring buffer or fallback query. */
#include <psz_ui_v5.h>

void NpcFollowRing_UpdateGoal(NpcFollowTask *task)
{
    NpcFollowState *follow = task->follow_state;
    s32 leader_id = follow->owner_id;
    VecFx32 fallback_pos;

    if (leader_id == LocalPlayer_GetActorId()) {
        NpcFollowRing *ring;
        const void *goal_pos;
        s32 ring_idx;

        follow = task->follow_state;
        ring = &follow->owner_buf->ring;
        ring_idx = ring->head_idx;
        if (ring_idx >= 0 && ring_idx < ring->capacity) {
            ring_idx--;
            if (ring_idx < 0)
                ring_idx += ring->capacity;
            goal_pos = &ring->entries[ring_idx];
        } else
            goal_pos = g_ZeroVecConstRef;
        NpcMoveCtrl_ApplyGoalVector(follow->move_ctrl, goal_pos);
    } else if (NpcFollowTask_QueryFallbackPos(task, &fallback_pos))
        NpcMoveCtrl_ApplyGoalVector(task->follow_state->move_ctrl, &fallback_pos);
    task->follow_state->active_flag = 0;
}
