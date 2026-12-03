// FUN_0208d0f0 - readable. matched: src/arm9/FUN_0208d0f0.c
/* Apply a party buff/heal packet (modes 1..4) across up to 4 target slots, handling local player and kind-3 allies. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PartyNet_ApplyBuffPacket(G8PartyBuffNetPkt *pkt)
{
    G8PartyBuffStatsSnap snap_copy;
    G8LocalPlayerBuffView *local_ply = G8_AS_LOCAL_BUFF_VIEW(G8LocalPlayer_GetActor());
    int slot_idx;
    if (!local_ply)
        return;
    for (slot_idx = 0; slot_idx < G8_PARTY_SLOT_COUNT; slot_idx++) {
        s8 *slot_base = G8_AS_S8_PTR(pkt) + slot_idx;
        G8BuffTargetActor *member = G8_AS_BUFF_TARGET_ACTOR(G8PartyActor_FindById(slot_base[4]));
        snap_copy = local_ply->snap;
        if (slot_base[4] == local_ply->actor_id) {
            switch (pkt->effect_mode) {
            case 1:
                G8Actor_ApplyBuffA(local_ply, pkt->power_val);
                break;
            case 2:
                G8Actor_ApplyBuffB(local_ply, G8_BUFF_SNAP_STAT_80(snap_copy), pkt->power_val);
                break;
            case 3:
                G8Actor_ApplyBuffB(local_ply, G8_BUFF_SNAP_STAT_80(snap_copy), pkt->power_val);
                G8Actor_ApplyBuffC(local_ply, G8_BUFF_SNAP_STAT_7C(snap_copy), pkt->power_val);
                break;
            case 4:
                G8Actor_ApplyBuffB(local_ply, G8_BUFF_SNAP_STAT_80(snap_copy), pkt->power_val);
                G8Actor_ApplyBuffC(local_ply, G8_BUFF_SNAP_STAT_7C(snap_copy), pkt->power_val);
                G8Actor_ApplyBuffD(local_ply, pkt->power_val);
                break;
            }
        } else if (member && G8_SELECT_NZ(member->get_actor_kind() == 3)) {
            switch (pkt->effect_mode) {
            case 3:
                G8Actor_ApplyBuffC(member, G8_BUFF_SNAP_STAT_7C(snap_copy), pkt->power_val);
                break;
            case 4:
                G8Actor_ApplyBuffC(member, G8_BUFF_SNAP_STAT_7C(snap_copy), pkt->power_val);
                G8Actor_ApplyBuffD(member, pkt->power_val);
                break;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
