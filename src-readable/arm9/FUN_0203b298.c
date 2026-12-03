// FUN_0203b298 - readable. matched: src/arm9/FUN_0203b298.c
/* Spawn a randomized terrain dust effect at the actor's root bone position and update auxiliary foot visuals in mode 0. */
#include "psz_game_v9.h"

void Player_SpawnGroundDustFx(G9DustStepActor *actor, s32 step_mode)
{
    G9DustEffectDesc fx_desc;
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    if (!actor->model_obj)
        return;
    {
        void *terrain_mgr = g_G9StageTerrainMgr;
        G9DustFxIds dust_ids;
        VecFx32 spawn_pos, fx_scale;
        u32 rule_desc[5];
        if (!terrain_mgr)
            return;
        {
            s32 query_flag = 1;
            G9DustFxIds *src_ids;
            if (step_mode == 1)
                query_flag = 0;
            src_ids = G9_AS_DUST_FX_IDS(G9TerrainMgr_GetStepFxIds(terrain_mgr, query_flag));
            dust_ids.group_id = src_ids->group_id;
            dust_ids.style_id = src_ids->style_id;
            dust_ids.sub_group = src_ids->sub_group;
        }
        G9Model_GetBoneMatrix(actor->model_obj, 0, &bone_m43, &bone_m33);
        G9GameFlow_CopyRuleDesc(rule_desc, g_G9GameFlowCtx);
        if (!G9PartyRule_CheckMask(rule_desc, 0)) {
            u32 scale_xz, scale_y;
            s32 sub_idx;
            G9EffectParam_Init(&fx_desc);
            fx_desc.yaw = actor->facing_yaw;
            spawn_pos.x = bone_m43.m[3][0];
            spawn_pos.y = 0;
            spawn_pos.z = bone_m43.m[3][2];
            fx_desc.pos = spawn_pos;
            fx_desc.group_id = dust_ids.group_id;
            fx_desc.style_id = dust_ids.style_id;
            for (sub_idx = 0; sub_idx < G9_DUST_FX_ID_COUNT; sub_idx++)
                fx_desc.sub_ids[sub_idx] = dust_ids.sub_group.sub_ids[sub_idx];
            fx_desc.flags &= ~G9_DUST_FX_CLEAR_BIT;
            fx_desc.flags |= G9_DUST_FX_SET_BIT;
            scale_xz = ((G9Rand_NextMod(G9_DUST_RAND_SPAN) + G9_DUST_RAND_BASE) << FX32_SHIFT) / G9_DUST_RAND_DIV;
            scale_y = ((G9Rand_NextMod(G9_DUST_RAND_SPAN) + G9_DUST_RAND_BASE) << FX32_SHIFT) / G9_DUST_RAND_DIV;
            fx_scale.x = G9_AS_S32(scale_xz);
            fx_scale.y = G9_AS_S32(scale_y);
            fx_scale.z = G9_AS_S32(scale_xz);
            fx_desc.scale = fx_scale;
            fx_desc.owner_id = actor->actor_id;
            G9Effect_Spawn(&fx_desc, 0, 0);
        }
        if (step_mode == 0)
            G9CharVisual_UpdateFootAux(actor, 0, actor->char_data);
    }
}
