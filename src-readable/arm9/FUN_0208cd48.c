// FUN_0208cd48 - readable. matched: src/arm9/FUN_0208cd48.c
/* Dispatch an incoming buff/debuff packet to a live party player or an enemy entity. */
#include <psz_net.h>

void NetSync_OnRecvBuffEffect(NetStatusEffectPkt *pkt)
{
    if (ItemSlot_IsValid(pkt->target_id)) {
        NetActor *member = PartyMgr_GetMemberActor(pkt->target_id);

        if (member && !PlayerActor_IsDeadScene(member))
            PlayerActor_ApplyBuff(member, pkt->effect_id, pkt->level, pkt->duration);
    } else if (EntityId_IsObject(pkt->target_id))
        EnemyMgr_ApplyBuff(pkt->target_id, pkt->effect_id, pkt->level, pkt->duration);
}
