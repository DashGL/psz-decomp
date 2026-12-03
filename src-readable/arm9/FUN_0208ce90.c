// FUN_0208ce90 - readable. matched: src/arm9/FUN_0208ce90.c
/* Teleport the arriving leader actor to packet coordinates, reset accompanying party members, and clear arrival flag. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PartyNet_HandleArrival(G8PartyArrivalPacket *pkt)
{
    VecFx32 dest_pos;
    if (G8Party_IsMemberValid(pkt->leader_id) == 1) {
        G8ArrivalEntity *leader = G8_AS_ARRIVAL_ENTITY(G8PartyActor_FindById(pkt->leader_id));
        if (leader && !G8_IsArrivalBlocked(leader)) {
            vec3_set(&dest_pos, pkt->pos_x, pkt->pos_y, pkt->pos_z);
            leader->arrival_sub_state = G8_AS_S8(pkt->sub_state);
            G8Actor_TeleportToPos(leader, &dest_pos, pkt->yaw);
            for (int slot_idx = 0; slot_idx < G8_PARTY_SLOT_COUNT; slot_idx++) {
                if (pkt->member_ids[slot_idx] != -1) {
                    G8ArrivalEntity *member = G8_AS_ARRIVAL_ENTITY(G8PartyActor_FindById(pkt->member_ids[slot_idx]));
                    if (member) {
                        G8Actor_ResetMovement(member);
                        if (G8Party_IsLocalActorId(pkt->member_ids[slot_idx]))
                            G8Hud_SetArrivalBanner(1);
                        if (pkt->leader_id != pkt->member_ids[slot_idx])
                            member->sync_countdown = G8_ARRIVAL_SYNC_RESET_VAL;
                        G8Hud_RefreshMemberSlot(pkt->member_ids[slot_idx]);
                    }
                }
            }
            leader->flags &= ~G8_ARRIVAL_PENDING_FLAG;
        }
    }
}

#ifdef __cplusplus
}
#endif
