// FUN_0203ac14 - readable. matched: src/arm9/FUN_0203ac14.c
/* Synchronize a player actor's XZ position with root-bone animation motion if walkable. */
#include <psz_stage_v5.h>

s32 PlayerActor_SyncRootMotionV5(PlayerActorV5 *actor)
{
    PlayerModel3DV5 *model = actor->model;

    if (model && !STAGE_V5_HAS_FLAG(actor->flags, PLAYER_V5_FLAG_NO_ROOT_SYNC)) {
        if (Model3D_IsAnimDoneV5(model, 0)) {
            actor->pos.x = actor->root_pos.x;
            actor->pos.z = actor->root_pos.z;
        } else {
            MtxFx43 root_m43;
            MtxFx33 root_m33;
            VecFx32 probe_pos;
            if (Model3D_GetRootMatrixV5(actor->model, 0, &root_m43, &root_m33) == 1) {
                vec3_set(&probe_pos, root_m43.m[3][0], actor->pos.y, root_m43.m[3][2]);
                if (!StageFloor_CheckWalkableV5(&probe_pos, PLAYER_V5_ROOT_FLOOR_RADIUS)) {
                    actor->pos.x = actor->root_pos.x;
                    actor->pos.z = actor->root_pos.z;
                } else {
                    actor->root_pos.x = root_m43.m[3][0];
                    actor->root_pos.z = root_m43.m[3][2];
                }
            }
        }
        return 1;
    }
    return 0;
}
