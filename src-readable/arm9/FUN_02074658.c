// FUN_02074658 - readable. matched: src/arm9/FUN_02074658.c
/* Apply an incoming room member sync packet to a remote lobby slot (0..3) and update friend status in mode 0. */
#include "psz_game_v8.h"

int RoomSyncMgr_ApplySlotPacket(G8RoomSyncMgr *mgr, G8LobbySyncPacket *pkt)
{
    int slot_idx = pkt->slot_index;
    if (slot_idx >= 0 && slot_idx < G8_LOBBY_SLOT_COUNT) {
        if (slot_idx != G8Lobby_GetLocalSlot(mgr)) {
            G8LobbyMemberSlot *slot = &mgr->slots[slot_idx];
            slot->net_id = pkt->net_id;
            slot->profile_id = pkt->profile_id;
            G8Lobby_CopyName(slot->name_buf, pkt->name_buf);
            G8Lobby_CopyExtra(slot->extra_buf, pkt->extra_buf);
            switch (G8NetMode_GetState(g_G8NetModeState)) {
            case 0: {
                int is_friend = G8FriendList_CheckProfile(&pkt->profile_id);
                if (is_friend == 1)
                    G8FriendList_UpdateEntry(&pkt->profile_id, pkt->net_id.a, pkt->net_id.b, pkt->extra_buf);
                mgr->slots[pkt->slot_index].state = (is_friend == 1) ? 4 : 1;
                return 1;
            }
            case -1:
            case 1:
                return 1;
            }
        }
    }
    return 0;
}
