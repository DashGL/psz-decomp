// FUN_0208db58 - readable. matched: src/arm9/FUN_0208db58.c
/* Build and transmit a party arrival packet (modes 1..4) and apply the teleport and member resets locally. */
#include "psz_game_v8.h"

void PartyNet_SendAndApplyArrival(void *unused_ctx, int leader_id, VecFx32 *dest_pos, int mode, u16 yaw, G8ArrivalMemberIds *members)
{
    G8ArrivalSendPacket pkt;
    VecFx32 teleport_pos;
    G8ArrivalActorRaw *leader;
    G8NetPkt_InitHeader(&pkt);
    G8NetPkt_SetMeta(&pkt, 2, 13, 28);
    pkt.pos.x = 0;
    pkt.pos.y = 0;
    pkt.pos.z = 0;
    pkt.yaw = 0;
    pkt.mode = 0;
    pkt.leader_id = -1;
    pkt.members.ids[0] = -1;
    pkt.members.ids[1] = -1;
    pkt.members.ids[2] = -1;
    pkt.members.ids[3] = -1;
    if (mode >= 1 && mode < 5) {
        G8Vec3_CopyFromPtr(&pkt.pos, dest_pos);
        pkt.yaw = yaw;
        pkt.mode = mode;
        pkt.leader_id = leader_id;
        pkt.members = *members;
        G8NetPacket_Send(&pkt);
    }
    leader = G8_AS_ARRIVAL_RAW(G8PartyActor_FindById(pkt.leader_id));
    if (leader) {
        int slot_idx;
        vec3_set(&teleport_pos, pkt.pos.x, pkt.pos.y, pkt.pos.z);
        leader->arrival_mode = pkt.mode;
        G8Actor_TeleportToPos(leader, &teleport_pos, pkt.yaw);
        for (slot_idx = 0; slot_idx < G8_PARTY_SLOT_COUNT; slot_idx++) {
            if (pkt.members.ids[slot_idx] != -1) {
                G8ArrivalActorRaw *member = G8_AS_ARRIVAL_RAW(G8PartyActor_FindById(pkt.members.ids[slot_idx]));
                if (member) {
                    G8Actor_ResetMovement(member);
                    if (G8Party_IsLocalActorId(pkt.members.ids[slot_idx]))
                        G8Hud_SetArrivalBanner(1);
                    if (pkt.leader_id != pkt.members.ids[slot_idx])
                        member->sync_countdown = G8_ARRIVAL_SYNC_RESET_VAL;
                    G8Hud_RefreshMemberSlot(pkt.members.ids[slot_idx]);
                }
            }
        }
        leader->flags &= ~G8_ARRIVAL_PENDING_FLAG;
    }
}
