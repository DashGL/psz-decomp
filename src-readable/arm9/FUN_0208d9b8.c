// FUN_0208d9b8 - readable. matched: src/arm9/FUN_0208d9b8.c
/* Broadcast a resource-delta simple action packet (action 7) and apply the signed delta locally. */
#include <psz_net.h>

void NetSync_SendResourceDelta(void *unused_ctx, s32 slot_idx, u32 amount)
{
    NetSimpleActionPkt pkt;
    NetActor *member;

    NetPacket_InitSimpleAction(&pkt);
    pkt.amount = amount;
    pkt.extra = 0;
    pkt.action_id = NET_SIMPLE_ACTION_RESOURCE;
    pkt.actor_id = slot_idx;
    NetSession_SendPacket(&pkt);
    member = PartyMgr_GetMemberActor(slot_idx);
    if (member)
        PlayerAction_ApplyResource(member, pkt.amount);
}
