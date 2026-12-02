// FUN_0208cd04 - readable. matched: src/arm9/FUN_0208cd04.c
/* Dispatch an incoming status-effect packet to either a party player or an enemy entity. */
#include <psz_net.h>

void NetSync_OnRecvStatusEffect(NetStatusEffectPkt *pkt)
{
    if (ItemSlot_IsValid(pkt->target_id)) {
        NetActor *member = PartyMgr_GetMemberActor(pkt->target_id);

        if (member)
            PlayerActor_ApplyStatus(member, pkt->effect_id, pkt->level, pkt->duration);
    } else if (EntityId_IsObject(pkt->target_id))
        EnemyMgr_ApplyStatus(pkt->target_id, pkt->effect_id, pkt->level, pkt->duration);
}
