// FUN_0204e608 - readable. matched: src/arm9/FUN_0204e608.c
/* Schedule a delayed heal callback for a party target and spawn the healing particle effect. */
#include <psz_stage_v5.h>

void BattleStatus_ApplyHealEffectV5(s32 caster_id, s32 target_id, u32 unused_arg, u32 heal_arg)
{
    if (STAGE_V5_IS_EQ_BOOL(ActorId_GetPartyKindV5(caster_id), 1)
        || STAGE_V5_IS_EQ_BOOL(ActorId_GetPartyKindV5(caster_id), 3))
        BattleTimer_ScheduleV5(30, BattleStatus_OnHealTimerV5, target_id, heal_arg);

    if (PartyMgr_IsLocalSlotV5(target_id)) {
        PlayerActorV5 *target = PartyMgr_GetActorByIdV5(target_id);
        if (target) {
            PlayerAtkEventV5 fx_ev;
            VecFx32 actor_pos;
            VecFx32 fx_pos;

            AtkEvent_InitV5(&fx_ev);
            fx_ev.atk_type = FX_V5_ATK_TYPE_HEAL_FX;
            fx_ev.owner_id = target_id;
            vec3_copy(&actor_pos, &target->pos);
            vec3_set(&fx_pos, actor_pos.x, actor_pos.y, actor_pos.z);
            fx_ev.pos = fx_pos;
            {
                u32 delay_val = STAGE_V5_U32(target_id) * 10;
                if (target_id > caster_id)
                    delay_val -= 10;
                fx_ev.flags_a = delay_val;
            }
            AtkEvent_SpawnV5(&fx_ev, 0, 0);
        }
    }
}
