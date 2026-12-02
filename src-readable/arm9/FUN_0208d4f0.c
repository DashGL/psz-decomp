// FUN_0208d4f0 - readable. matched: src/arm9/FUN_0208d4f0.c
/* Build and send an unreliable player position/yaw/PB-ready packet for party slots 0..3. */
#include <psz_net.h>
#pragma opt_dead_assignments off

void NetSync_SendPlayerPos(void *unused_ctx, s32 slot_idx, s32 *pos_vec, u16 yaw)
{
    NetPlayerPosPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_PLAYER_POS, sizeof(pkt));
    pkt.pos_x = 0;
    pkt.pos_z = 0;
    pkt.slot_idx = NET_SENTINEL_NONE;
    pkt.pb_ready = 0;
    pkt.yaw = 0;
    if (slot_idx >= 0 && slot_idx <= NET_PARTY_MAX_SLOTS - 1) {
        NetActor *member;

        pkt.pos_x = pos_vec[0];
        pkt.pos_z = pos_vec[2];
        pkt.slot_idx = NET_TO_S8(slot_idx);
        pkt.yaw = yaw;
        member = PartyMgr_GetMemberActor(slot_idx);
        if (member) {
            if (member->hp_sub.pb_gauge < NET_PB_GAUGE_FULL)
                pkt.pb_ready = 0;
            else
                pkt.pb_ready = 1;
        }
        NetSession_SendPacketFast(&pkt);
    }
}
