// FUN_0204e438 - readable. matched: src/arm9/FUN_0204e438.c
/* Send a revive status packet for a party target and spawn the vertical revive visual effect. */
#include <psz_stage_v5.h>

void BattleStatus_ApplyReviveV5(s32 caster_id, s32 target_id)
{
    if (STAGE_V5_IS_EQ_BOOL(ActorId_GetPartyKindV5(caster_id), 1)
        || STAGE_V5_IS_EQ_BOOL(ActorId_GetPartyKindV5(caster_id), 3)) {
        BattleReviveMsgV5 msg;
        BattleReviveMsg_InitV5(&msg);
        msg.bytes[4] = target_id;
        msg.bytes[5] = 1;
        msg.bytes[6] = 30;
        NetPkt_SendV5(&msg);
    }
    if (PartyMgr_IsLocalSlotV5(target_id) && PartyMgr_GetActorByIdV5(target_id)) {
        PlayerAtkEventV5 fx_ev;
        VecFx32 up_offset;

        AtkEvent_InitV5(&fx_ev);
        fx_ev.owner_id = target_id;
        fx_ev.atk_type = FX_V5_ATK_TYPE_REVIVE_FX;
        up_offset.x = 0;
        up_offset.y = FX32_ONE;
        up_offset.z = 0;
        fx_ev.pos = up_offset;
        fx_ev.flags_b |= FX_V5_REVIVE_FLAG_A;
        fx_ev.flags_b |= FX_V5_REVIVE_FLAG_B;
        fx_ev.words3[1] = 0;
        fx_ev.flags_a = BattleStatus_CalcReviveDelayV5(fx_ev.owner_id, caster_id);
        AtkEvent_SpawnV5(&fx_ev, 0, 0);
    }
}
