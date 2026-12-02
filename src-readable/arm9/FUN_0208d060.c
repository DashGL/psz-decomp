// FUN_0208d060 - readable. matched: src/arm9/FUN_0208d060.c
/* Apply an incoming Slow area-effect packet to the local player when listed in the target mask. */
#include <psz_net.h>

void NetSync_OnRecvSlow(NetBuffPairPkt *pkt)
{
    NetActor *local_actor = PartyMgr_GetLocalActor();

    if (local_actor) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++) {
            s32 target_id = pkt->target_slots[slot_idx];

            if (target_id == local_actor->player_id)
                PlayerActor_ApplySlow(local_actor, pkt->arg_a, pkt->arg_b);
        }
    }
}
