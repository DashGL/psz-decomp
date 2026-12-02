// FUN_0208d02c - readable. matched: src/arm9/FUN_0208d02c.c
/* Apply an incoming Shifta area-buff packet to the local player when listed in the target mask. */
#include <psz_net.h>

void NetSync_OnRecvShifta(NetShiftaPkt *pkt)
{
    NetActor *local_actor = PartyMgr_GetLocalActor();

    if (local_actor) {
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < NET_PARTY_MAX_SLOTS; slot_idx++) {
            s32 target_id = pkt->target_slots[slot_idx];

            if (target_id == local_actor->player_id)
                PlayerActor_ApplyShifta(local_actor, pkt->power, pkt->duration);
        }
    }
}
