// FUN_02075ce4 - readable. matched: src/arm9/FUN_02075ce4.c
/* Validate an actor ground position against stage collision, updating model visibility or snapping to safe spawn. */
#include <psz_game_v6.h>

void ActorWorld_SyncGroundPosition(G6PlayerActor *actor)
{
    G6Mat43S32 bone_m43;
    G6Mat33S32 bone_m33;
    VecFx32 bone_ground;

    {
        void *cam_mgr = g_FieldCameraMgr;
        if (!actor->model || !cam_mgr)
            return;
    }
    if (Model_HasAnimLayer(actor->model, 0)) {
        if (Model_GetBoneTransform(actor->model, 0, &bone_m43, &bone_m33) == 1) {
            vec3_set(&bone_ground, bone_m43.w[9], actor->world_pos.y, bone_m43.w[11]);
            if (StageWorld_IsGroundValid(&bone_ground, 256))
                return;
            if (actor->action_state == 15 && Model_GetAnimFrame(actor->model, 0) < 8192)
                actor->model->render_flags &= ~4u;
            else
                actor->model->render_flags |= 4u;
        } else
            actor->model->render_flags &= ~4u;
    } else {
        VecFx32 cur_ground;
        VecFx32 prev_ground;

        actor->model->render_flags &= ~4u;
        vec3_set(&cur_ground, actor->world_pos.x, actor->world_pos.y, actor->world_pos.z);
        if (StageWorld_IsGroundValid(&cur_ground, 256))
            return;
        vec3_set(&prev_ground, actor->prev_pos.x, actor->prev_pos.y, actor->prev_pos.z);
        if (!StageWorld_IsGroundValid(&cur_ground, 256)) {
            if (G6_ENUM_ZERO(actor->actor_flags & 8u)) {
                void *map_mgr = g_FieldMapMgr;
                VecFx32 spawn_pos = g_DefaultSpawnPos;
                u16 spawn_angle = 0;

                if (!map_mgr)
                    return;
                StageMap_GetDefaultSpawn(map_mgr, &spawn_pos, &spawn_angle);
                actor->world_pos.x = spawn_pos.x;
                actor->world_pos.y = spawn_pos.y;
                actor->world_pos.z = spawn_pos.z;
            } else
                VecFx32_CopyTo(&actor->world_pos, &actor->safe_pos);
        } else
            VecFx32_CopyTo(&actor->world_pos, &actor->prev_pos);
    }
}
