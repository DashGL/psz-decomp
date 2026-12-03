// FUN_020853a8 - readable. matched: src/arm9/FUN_020853a8.c
/* Notify active party members whose sync_flag is clear via sync packets and mirror their coordinates to outputs. */
#include "psz_game_v8.h"

void PartyMgr_SyncUnflaggedSlots(void)
{
    if (g_G8PartyMgr) {
        int slot_idx;
        for (slot_idx = 0; slot_idx < G8_PARTY_SLOT_COUNT; slot_idx++) {
            G8PartyMemberSlot *slot_entry = &g_G8PartyMgr->slots[slot_idx];
            if (slot_entry->status != -1 && G8_ENUM_BOOL(slot_entry->sync_flag == 0)) {
                G8PartyMemberActor *member_actor = slot_entry->actor;
                G8PartyMemberPos *pos_info;
                if (member_actor) {
                    G8PartySyncPacket sync_pkt;
                    G8PartyActor_PreSyncSingle(member_actor);
                    G8PartySyncPkt_Init(&sync_pkt);
                    sync_pkt.field_04 = 0;
                    sync_pkt.field_06 = 0;
                    sync_pkt.kind = G8_PARTY_SYNC_PKT_KIND;
                    sync_pkt.actor_id = G8_AS_U16(member_actor->actor_id);
                    G8NetPacket_Send(&sync_pkt);
                }
                pos_info = &slot_entry->pos_rec;
                {
                    G8PartySyncOutput *out_arr = g_G8PartyMgr->outputs;
                    out_arr[slot_idx].coord_x = pos_info->coord_x;
                    out_arr[slot_idx].coord_y = pos_info->coord_y;
                    out_arr[slot_idx].status_flag = 0;
                }
            }
        }
    }
}
