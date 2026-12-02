// FUN_0208da98 - readable. matched: src/arm9/FUN_0208da98.c
/* Broadcast a simple action-6 packet and invoke virtual callback slot 27 on the local actor. */
#include <psz_net.h>

void NetSync_SendActionVcall27(void *unused_ctx, s32 slot_idx)
{
    NetSimpleActionPkt pkt;
    NetActor *member;

    NetPacket_InitSimpleAction(&pkt);
    pkt.action_id = NET_SIMPLE_ACTION_VCALL27;
    pkt.actor_id = slot_idx;
    NetSession_SendPacket(&pkt);
    member = PartyMgr_GetMemberActor(slot_idx);
    if (member)
        member->vtable->on_action_vcall27(member);
}
