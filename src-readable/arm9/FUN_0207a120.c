// FUN_0207a120 - readable. matched: src/arm9/FUN_0207a120.c
/* Build a kind-15 effect spawn request offset from a player bone or world position and spawn it. */
#include <psz_game_v6.h>

void *FieldEffect_SpawnForActor(s32 actor_id, VecFx32 *world_pos, s32 yaw_angle,
                                s32 spawn_option, s32 attach_bone)
{
    G6EffectSpawnReq req;
    s32 bone_m43[12];
    s32 bone_m33[9];
    G6EffectActor *actor_ptr;
    VecFx32 spawn_pos;
    s32 resolved_yaw = yaw_angle;

    EffectSpawnReq_Init(&req);
    req.effect_kind = 15;
    EffectSpawnReq_BindKind(&req, 15);
    EffectSpawnReq_LoadSpec(&req, req.effect_kind);
    if (ActorId_IsPlayer(actor_id)) {
        actor_ptr = ActorPool_GetById(actor_id);
        if (actor_ptr && actor_ptr->model) {
            Model_GetBoneTransform(actor_ptr->model, 2, bone_m43, bone_m33);
            resolved_yaw = actor_ptr->yaw;
            vec3_set(&spawn_pos,
                     bone_m43[9] + G6_FX32_MUL_TRUNC(2252, g_SinCosTable[G6_TRIG_PAIR_S32(resolved_yaw)]),
                     bone_m43[10],
                     bone_m43[11] + G6_FX32_MUL_TRUNC(2252, g_SinCosTable[G6_TRIG_PAIR_S32(resolved_yaw) + 1]));
            req.pos = spawn_pos;
            req.rot_y = G6_AS_U16(resolved_yaw);
        }
    } else {
        req.pos = *world_pos;
        req.rot_y = G6_AS_U16(resolved_yaw);
    }
    if (attach_bone >= 0) {
        req.attach_slot = 3;
        req.attach_bone = attach_bone;
        req.attach_extra = -1;
        req.spawn_flags |= G6_EFFECT_FLAG_ATTACHED;
    }
    return EffectMgr_SpawnWithOption(&req, spawn_option);
}
