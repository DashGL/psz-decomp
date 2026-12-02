// FUN_0208cd94 - readable. matched: src/arm9/FUN_0208cd94.c
/* Resolve a valid party player from the sync packet and invoke virtual callback slot 53. */
#include <psz_net.h>

void NetSync_OnRecvPlayerVcall53(NetVcall53Pkt *pkt)
{
    if (ItemSlot_IsValid(pkt->target_id)) {
        NetActor *member = PartyMgr_GetMemberActor(pkt->target_id);

        if (member)
            member->vtable->on_sync_vcall53(member, pkt->sync_val, 1, 1);
    }
}
