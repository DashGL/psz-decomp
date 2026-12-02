// FUN_0208d39c - readable. matched: src/arm9/FUN_0208d39c.c
/* Synchronize a remote player's primary status effect and two buff channels from a status packet. */
#include <psz_net.h>

void NetSync_OnRecvStatusSync(NetStatusSyncPkt *pkt)
{
    NetActor *slot_actor = PartyMgr_GetSlotActor(pkt->slot_idx);

    if (slot_actor) {
        s32 status_val = pkt->primary_status;
        s32 chan_idx;

        if (status_val >= 0 && status_val < NET_STATUS_PRIMARY_COUNT)
            PlayerActor_ApplyStatus(slot_actor, status_val, 1, NET_STATUS_SYNC_DURATION);
        else
            PlayerActor_ApplyStatus(slot_actor, NET_SENTINEL_NONE, 0, 0);
        for (chan_idx = 0; chan_idx < NET_STATUS_BUFF_CHANNELS; chan_idx++) {
            status_val = pkt->buff_levels[chan_idx];
            if (status_val)
                PlayerActor_ApplyBuff(slot_actor, chan_idx, status_val, NET_STATUS_SYNC_DURATION);
            else
                PlayerActor_ApplyBuff(slot_actor, chan_idx, 0, 0);
        }
    }
}
