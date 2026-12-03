// FUN_0209bb5c - readable. matched: src/arm9/FUN_0209bb5c.c
/* Check all 4 party slots against a revival pad's range, reviving AI allies directly or broadcasting a net revive packet. */
#include "psz_game_v8.h"

void RevivePad_CheckParty(G8RevivePadObj *pad)
{
    G8RevivePadSnap snap_copy;
    int slot_idx;
    if (pad->sub->active_flag != 1)
        return;
    snap_copy = *pad->snap;
    if (snap_copy.pad_mode)
        return;
    if (snap_copy.zone_code - G8_REVIVE_PAD_ZONE_BASE != G8NetMode_GetLocalSlot(g_G8NetModeState))
        return;
    for (slot_idx = 0; slot_idx <= 3; slot_idx++) {
        G8ReviveActorPos *member = G8Actor_FindById(G8Roster_GetActorId(g_G8PartyRoster, slot_idx));
        if (member && G8Actor_IsDowned(member) && G8ActionActor_IsLocked(member)) {
            VecFx32 member_pos = member->pos;
            VecFx32 diff;
            G8RevivePadPacket pkt;
            VecFx32 pad_pos = pad->pos;
            int net_id;
            diff.x = member_pos.x - pad_pos.x;
            diff.y = member_pos.y - pad_pos.y;
            diff.z = member_pos.z - pad_pos.z;
            if (VEC_Mag(&diff) < G8_REVIVE_PAD_RANGE) {
                if (G8Party_GetMemberKind(slot_idx) == 3) {
                    member = G8PartyActor_FindById(slot_idx);
                    if (member && G8Actor_IsDowned(member) && G8ActionActor_IsLocked(member)) {
                        if (member)
                            G8Actor_TriggerRevive(member, 0x22);
                    }
                } else {
                    G8StageObj_GetNetId(&net_id, pad);
                    G8RevivePkt_Init(&pkt, &net_id, 2);
                    pkt.group_id = G8StageObj_GetGroupId(pad);
                    pkt.slot_idx = G8_AS_S8(slot_idx);
                    G8NetPacket_Send(&pkt);
                }
            }
        }
    }
}
