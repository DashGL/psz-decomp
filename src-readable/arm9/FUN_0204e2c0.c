// FUN_0204e2c0 - readable. matched: src/arm9/FUN_0204e2c0.c
/* Broadcast a technique buff event if cast by a player or NPC, filter NPC rules, and spawn buff effect 11 on target. */
#include "psz_game_v9.h"

void Tech_BroadcastAndSpawnBuff(u32 source_id, u32 target_id)
{
    G9EffectSpawnDesc fx_desc;
    u32 rule_desc[5];
    VecFx32 up_offset;
    if (G9_ENUM_BOOL(G9Actor_GetKind(source_id) == G9_ACTOR_KIND_PLAYER)
        || G9_ENUM_BOOL(G9Actor_GetKind(source_id) == G9_ACTOR_KIND_NPC))
        G9NetEvent_Dispatch(G9_NET_EVENT_BUFF_CAST, G9_AS_VOID_PTR(G9TechEvent_OnBuffCast), source_id, target_id);
    if (G9_ENUM_BOOL(G9Actor_GetKind(target_id) == G9_ACTOR_KIND_NPC)) {
        u32 *cfg_words = g_G9PartyConfigWords;
        rule_desc[0] = cfg_words[9];
        rule_desc[1] = cfg_words[10];
        rule_desc[2] = cfg_words[11];
        rule_desc[3] = cfg_words[12];
        rule_desc[4] = cfg_words[13];
        if (G9PartyRule_CheckMask(rule_desc, 0))
            return;
    }
    if (G9Actor_IsVisible(target_id) && G9Actor_FindById(target_id)) {
        G9EffectParam_Init(&fx_desc);
        fx_desc.owner_id = target_id;
        fx_desc.effect_kind = G9_EFFECT_KIND_TECH_BUFF;
        up_offset.x = 0;
        up_offset.y = FX32_ONE;
        up_offset.z = 0;
        fx_desc.pos = up_offset;
        fx_desc.flags |= G9_TECH_BUFF_FLAG_A;
        fx_desc.flags |= G9_TECH_BUFF_FLAG_B;
        fx_desc.param_a = G9_TECH_BUFF_PARAM_A;
        fx_desc.param_b = G9_TECH_BUFF_PARAM_B;
        fx_desc.param_c = G9_TECH_BUFF_PARAM_C;
        fx_desc.sub_id = 0;
        fx_desc.facing_param = G9Effect_ResolveFacing(fx_desc.owner_id, source_id);
        G9Effect_Spawn(&fx_desc, 0, 0);
    }
}
