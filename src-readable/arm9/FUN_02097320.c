// FUN_02097320 - readable. matched: src/arm9/FUN_02097320.c
/* Compute the effective engagement range (scaled to 3/4) for an NPC attack, weapon, or technique action. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcAi_ComputeActionRange(s32 *out_range, NpcAiRangeCtx *ctx, s8 *action_desc)
{
    s32 sub_id;
    s32 npc_lvl;

    *out_range = ctx->default_range;
    switch (action_desc[0]) {
    case NPC_AI_RANGE_KIND_TECH_A:
        sub_id = action_desc[1];
        npc_lvl = NpcDataStore_GetLevel(NpcDataStore_GetInstance(), ctx->npc_index);
        *out_range = NpcTech_GetInfo(sub_id / 2, npc_lvl, UIV7_IS_NONZERO(sub_id & 1)).range_fx();
        break;
    case NPC_AI_RANGE_KIND_TECH_B:
        sub_id = action_desc[1];
        npc_lvl = NpcDataStore_GetLevel(NpcDataStore_GetInstance(), ctx->npc_index);
        *out_range = NpcTech_GetInfo(sub_id / 2 + 5, npc_lvl, UIV7_IS_NONZERO(sub_id & 1)).range_fx();
        break;
    case NPC_AI_RANGE_KIND_FIXED:
        *out_range = UiV7_FxSqrt(NPC_AI_FIXED_RANGE_SQ) - NPC_AI_FIXED_RANGE_PAD;
        break;
    case NPC_AI_RANGE_KIND_MELEE:
        sub_id = action_desc[1];
        if (UIV7_U8_RANGE(sub_id, 2, 1))
            *out_range = ctx->default_range * 2;
        else if (sub_id == 4) {
            NpcRangeActor *npc_actor = UIV7_AS_PTR(NpcRangeActor, NpcCmd_ResolveActor(ctx->cmd_handle));
            if (npc_actor) {
                s32 wpn_class = npc_actor->weapon_class;
                *out_range = WeaponParam_GetRecord(wpn_class, Actor_GetWeaponSubId(npc_actor))[5] << 9;
            } else
                *out_range = ctx->default_range;
        } else
            *out_range = ctx->default_range;
        break;
    case NPC_AI_RANGE_KIND_RANGED:
        if (UIV7_U8_RANGE(action_desc[1], 2, 1))
            *out_range = ctx->default_range * 2;
        else
            *out_range = ctx->default_range;
        break;
    default:
        *out_range = ctx->default_range;
        break;
    }
    *out_range = *out_range - (*out_range >> 2);
}

#ifdef __cplusplus
}
#endif
