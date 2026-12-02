// FUN_0208da28 - readable. matched: src/arm9/FUN_0208da28.c
/* Broadcast an exit-guard action packet (action 9) and exit guard state locally. */
#include <psz_net.h>

void NetSync_SendExitGuard(void *unused_ctx, s32 slot_idx)
{
    NetSimpleActionPkt pkt;
    NetActor *member;

    NetPacket_InitSimpleAction(&pkt);
    pkt.amount = 0;
    pkt.extra = 0;
    pkt.action_id = NET_SIMPLE_ACTION_GUARD_OFF;
    pkt.actor_id = slot_idx;
    NetSession_SendPacket(&pkt);
    member = PartyMgr_GetMemberActor(slot_idx);
    if (member)
        PlayerAction_ExitGuard(member);
}
