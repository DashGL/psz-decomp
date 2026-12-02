// FUN_0204f848 - readable. matched: src/arm9/FUN_0204f848.c
/* Handle a received technique packet by applying cost and spawning the technique's attack event. */
#include <psz_stage_v5.h>

void BattleNet_HandleTechActionV5(BattleTechPktInV5 *in_pkt)
{
    VecFx32 actor_pos;
    PlayerAtkEventV5 atk_ev;
    s32 local_id = PartyMgr_SlotToActorIdV5(NetSession_GetLocalSlotV5());
    s32 allowed;
    s32 tech_kind;
    PlayerActorV5 *actor;

    if (in_pkt->actor_id == local_id) {
        if (local_id == in_pkt->src_slot)
            allowed = 1;
        else
            allowed = 0;
    } else
        allowed = 1;
    if (!allowed)
        return;

    BattleTech_ApplyCostV5(in_pkt->actor_id, in_pkt->tech_arg, in_pkt->tech_elem);
    if (!PartyMgr_IsLocalSlotV5(in_pkt->actor_id))
        return;

    actor = PartyMgr_GetActorByIdV5(in_pkt->actor_id);
    if (!actor)
        return;

    switch (in_pkt->tech_tier) {
    case 0:
    default:
        tech_kind = FX_V5_TECH_KIND_A;
        break;
    case 1:
        tech_kind = FX_V5_TECH_KIND_B;
        break;
    case 2:
        tech_kind = FX_V5_TECH_KIND_C;
        break;
    }

    AtkEvent_InitV5(&atk_ev);
    vec3_copy(&actor_pos, &actor->pos);
    atk_ev.pos = actor_pos;
    atk_ev.yaw = actor->yaw;
    atk_ev.owner_id = in_pkt->actor_id;
    atk_ev.atk_type = tech_kind;
    atk_ev.flags_a = in_pkt->tech_flag;
    AtkEvent_SpawnV5(&atk_ev, in_pkt->tech_sub, 0);
}
