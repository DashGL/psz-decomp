// FUN_020bda44 - readable. matched: src/arm9/FUN_020bda44.c
/* Sync the 4 Wi-Fi party peer slots with DWC connection status, allocating or freeing remote peer buffers. */
#include "psz_game_v10.h"

void WifiParty_SyncPeerSlots(G10WifiPartyState *party)
{
    u8 slot;

    party->local_slot = G10_DwcGetMyAid();
    party->leader_slot = -1;
    for (slot = 0; slot < G10_WIFI_MAX_PEERS; slot++) {
        if (slot == party->local_slot || G10_DwcIsPeerConnected(slot) == 1) {
            if (party->leader_slot == -1)
                party->leader_slot = slot;
            if (!party->peer_active[slot]) {
                party->peer_active[slot] = 1;
                party->peer_timers[slot] = 0;
                if (slot != party->local_slot) {
                    if (!party->send_queues[slot]) {
                        void *queue = psz_new(G10_WIFI_SEND_OBJ_SIZE);
                        if (queue)
                            queue = G10_WifiQueueInit(queue, party->queue_alloc_arg, G10_WIFI_SEND_BUF_CAP);
                        party->send_queues[slot] = queue;
                    }
                    if (!party->recv_bufs[slot])
                        party->recv_bufs[slot] = G10_WifiAllocRecvBuf(G10_WIFI_RECV_BUF_SIZE);
                    G10_DwcSetRecvBuffer(slot, party->recv_bufs[slot], G10_WIFI_RECV_BUF_SIZE);
                }
            }
        } else {
            party->peer_active[slot] = 0;
            G10_WifiPartyCleanupSlot(party, slot);
        }
    }
    G10_WifiSyncBarrier(0);
}
