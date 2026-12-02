// FUN_0208d9f4 - readable. matched: src/arm9/FUN_0208d9f4.c
/* Broadcast an enter-guard action packet (action 8) and enter guard state locally. */
#include <psz_net.h>

void NetSync_SendEnterGuard(void *unused_ctx, s32 slot_idx)
{
    NetSimpleActionPkt pkt;
    NetActor *member;

    NetPacket_InitSimpleAction(&pkt);
    pkt.amount = 0;
    pkt.extra = 0;
    pkt.action_id = NET_SIMPLE_ACTION_GUARD_ON;
    pkt.actor_id = slot_idx;
    NetSession_SendPacket(&pkt);
    member = PartyMgr_GetMemberActor(slot_idx);
    if (member)
        PlayerAction_EnterGuard(member);
}
