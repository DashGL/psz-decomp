// FUN_02098d9c - readable. matched: src/arm9/FUN_02098d9c.c
/* Assign a new movement goal vector to the controlled NPC actor, clear movement lock bits, and notify the controller. */
#include <psz_ui_v5.h>

void NpcMoveCtrl_ApplyGoalVector(void *move_ctrl, const void *goal_vec)
{
    NpcMoveActor *move_actor = NpcMoveCtrl_GetMoveActor(move_ctrl);

    if (move_actor) {
        NpcMoveActor_SetTargetVec(move_actor, goal_vec);
        move_actor->move_flags &= ~NPC_MOVE_FLAG_LOCK_B;
        move_actor->move_flags &= ~NPC_MOVE_FLAG_LOCK_A;
        NpcMoveCtrl_OnGoalApplied(move_ctrl);
    }
}
