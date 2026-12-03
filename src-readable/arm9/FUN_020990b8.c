// FUN_020990b8 - readable. matched: src/arm9/FUN_020990b8.c
/* Estimate the target's velocity vector and steer the AI runner toward the predicted intercept point, or stop. */
#include "psz_game_v8.h"

void AiCtrl_UpdateLeadTarget(G8AiLeadOwner *ctrl)
{
    VecFx32 target_pos, vel_vec, intercept_pt;
    void *handle;
    int move_speed, heading_speed;
    if (!G8Ai_GetTargetPosition(ctrl, &target_pos))
        return;
    vel_vec = g_G8ZeroVec3_Unk;
    handle = G8Roster_GetActorId(g_G8ActorRoster, ctrl->brain->target_slot);
    if (handle) {
        if (G8TargetId_IsEntity(ctrl->brain->target_slot)) {
            if (!(g_G8AiLeadInitFlag & 1)) {
                g_G8AiLeadScaleWrite = 410;
                g_G8AiLeadInitFlag |= 1;
            }
            handle = G8Roster_GetEnemyObj(handle);
            if (handle) {
                G8EnemyActor_GetForward(handle, &vel_vec);
                G8Vec3_ScaleByFx(&vel_vec, &g_G8AiLeadScaleRead);
                move_speed = G8EnemyActor_GetSpeed(handle);
                G8Vec3_ScaleByFx(&vel_vec, &move_speed);
            }
        } else if (G8TargetId_IsPoint(ctrl->brain->target_slot)) {
            G8AiYawActor *yaw_actor = G8Actor_FindById(handle);
            if (yaw_actor) {
                vel_vec.x = g_G8TrigTable[2 * (yaw_actor->yaw >> 4)];
                vel_vec.z = g_G8TrigTable[2 * (yaw_actor->yaw >> 4) + 1];
                heading_speed = G8Actor_QuerySyncMode(yaw_actor);
                G8Vec3_ScaleByFx(&vel_vec, &heading_speed);
            }
        }
    }
    if (G8AiRunner_SolveLeadPoint(ctrl->brain->runner, &intercept_pt, &ctrl->lead_param, &target_pos, &vel_vec))
        G8AiRunner_MoveToward(ctrl->brain->runner, &intercept_pt);
    else
        G8AiRunner_StopMove(ctrl->brain->runner);
}
