// FUN_020747a4 - readable. matched: src/arm9/FUN_020747a4.c
/* Every 30 frames while ready, detect changes in the 4 room status bytes and broadcast a status sync packet. */
#include "psz_game_v8.h"

#pragma always_inline on

void RoomSyncMgr_TickStatusSync(G8RoomSyncMgr *mgr)
{
    G8LobbyStatusPacket pkt;
    int slot_idx;
    if (G8Lobby_IsStatusReady(mgr) == 1) {
        mgr->sync_timer++;
        if (mgr->sync_timer >= G8_LOBBY_SYNC_INTERVAL) {
            if (G8_RoomStatusChanged(mgr) == 1) {
                s8 *src_ptr;
                G8NetPkt_InitHeader(&pkt);
                G8NetPkt_SetMeta(&pkt, G8_LOBBY_STATUS_PKT_GROUP,
                                 G8_LOBBY_STATUS_PKT_SUB, G8_LOBBY_STATUS_PKT_SIZE);
                pkt.local_slot = -1;
                for (slot_idx = 0; slot_idx < G8_LOBBY_SLOT_COUNT; slot_idx++)
                    pkt.flags[slot_idx] = 0;
                src_ptr = mgr->cur_status;
                pkt.local_slot = G8Lobby_GetLocalSlot(mgr);
                for (slot_idx = 0; slot_idx < G8_LOBBY_SLOT_COUNT; slot_idx++)
                    pkt.flags[slot_idx] = *src_ptr++;
                G8NetPacket_Send(&pkt);
                for (slot_idx = 0; slot_idx < G8_LOBBY_SLOT_COUNT; slot_idx++)
                    mgr->prev_status[slot_idx] = mgr->cur_status[slot_idx];
            }
            mgr->sync_timer = 0;
        }
    }
}
