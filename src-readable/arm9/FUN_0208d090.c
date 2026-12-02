// FUN_0208d090 - readable. matched: src/arm9/FUN_0208d090.c
/* Apply an incoming Deband area-buff packet to the local player when listed in the target mask. */
#include <psz_net.h>

void NetSync_OnRecvDeband(NetBuffPairPkt *pkt)
{
    NetActor *local_actor = PartyMgr_GetLocalActor();

    if (local_actor) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++) {
            s32 target_id = pkt->target_slots[slot_idx];

            if (target_id == local_actor->player_id)
                PlayerActor_ApplyDeband(local_actor, pkt->arg_a, pkt->arg_b);
        }
    }
}
