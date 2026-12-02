// FUN_0204a084 - readable. matched: src/arm9/FUN_0204a084.c
/* Map an aura effect kind to its bone attachment mode, apply descriptor, and snap to actor bone 2. */
#include <psz_game_v6.h>

void AuraEffect_Configure(G6AuraInitView *aura, u32 *input_req)
{
    u32 desc_buf[25];
    u32 bone_m43[12];
    u32 bone_m33[9];
    s32 attach_mode = -1;

    switch (input_req[21]) {
    case 59:
        aura->variant_id = 4;
        attach_mode = 7;
        break;
    case 60:
        aura->variant_id = 0;
        attach_mode = 3;
        break;
    case 61:
        aura->variant_id = 2;
        attach_mode = 5;
        break;
    case 62:
        aura->variant_id = 3;
        attach_mode = 6;
        break;
    case 63:
        aura->variant_id = 1;
        attach_mode = 4;
        break;
    case 64:
        aura->variant_id = 5;
        attach_mode = 8;
        break;
    case 65:
        break;
    }
    EffectSpawnReq_Copy(desc_buf, input_req);
    desc_buf[17] = 1;
    desc_buf[19] = G6_AS_U32(-1);
    desc_buf[18] = G6_AS_U32(attach_mode);
    EffectBase_ApplySpawnReq(aura, desc_buf, 0);
    if (ActorPool_IsValidId(aura->owner_actor_id)) {
        G6EffectActor *owner_actor = ActorPool_GetById(aura->owner_actor_id);
        if (owner_actor) {
            void *owner_model = owner_actor->model;
            if (owner_model) {
                VecFx32 bone_pos;
                Model_GetBoneTransform(owner_model, 2, bone_m43, bone_m33);
                vec3_set(&bone_pos, G6_AS_S32(bone_m43[9]), G6_AS_S32(bone_m43[10]), G6_AS_S32(bone_m43[11]));
                aura->pos = bone_pos;
            }
        }
    }
    if (aura->variant_id == 1) {
        VecFx32 zero_vec;
        aura->sub_counter = 16;
        zero_vec.x = 0;
        zero_vec.y = 0;
        zero_vec.z = 0;
        aura->scale = zero_vec;
        aura->saved_scale = *G6_AS_CONST_VEC3_PTR(input_req + 11);
        aura->remain_frames = 24;
        aura->step_kind = 2;
        aura->aux_timer = 25;
    }
}
