// FUN_020852fc - readable. matched: src/arm9/FUN_020852fc.c
/* Notify all active party member actors via sync packets and mirror each member's coordinates to outputs. */
#include "psz_game_v8.h"

void PartyMgr_SyncAllActiveSlots(void)
{
    int slot_idx;
    if (!g_G8PartyMgr)
        return;
    for (slot_idx = 0; slot_idx < G8_PARTY_SLOT_COUNT; slot_idx++) {
        G8PartyMemberSlot *slot_arr = g_G8PartyMgr->slots;
        if (slot_arr[slot_idx].status != -1) {
            G8PartyMemberActor *member_actor = slot_arr[slot_idx].actor;
            G8PartySyncOutput *out_arr;
            G8PartyMemberPos *pos_info;
            if (member_actor) {
                G8PartySyncPacket sync_pkt;
                G8PartyActor_PreSyncAll(member_actor);
                G8PartySyncPkt_Init(&sync_pkt);
                sync_pkt.field_04 = 0;
                sync_pkt.field_06 = 0;
                sync_pkt.kind = G8_PARTY_SYNC_PKT_KIND;
                sync_pkt.actor_id = member_actor->actor_id;
                G8NetPacket_Send(&sync_pkt);
            }
            out_arr = g_G8PartyMgr->outputs;
            pos_info = &slot_arr[slot_idx].pos_rec;
            out_arr[slot_idx].coord_x = pos_info->coord_x;
            out_arr[slot_idx].coord_y = pos_info->coord_y;
            out_arr[slot_idx].status_flag = 0;
        }
    }
}
