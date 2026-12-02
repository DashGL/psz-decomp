// FUN_0208d638 - readable. matched: src/arm9/FUN_0208d638.c
/* Build and send a player warp/position sync packet (command 4) for valid party slots 0..3. */
#include <psz_net.h>

void NetSync_SendPlayerWarp(void *unused_ctx, s32 slot_idx, s32 *pos_vec, s32 warp_val, u8 warp_flag)
{
    NetPlayerWarpPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_PLAYER_WARP, sizeof(pkt));
    pkt.pos_x = 0;
    pkt.pos_z = 0;
    pkt.warp_val = 0;
    pkt.warp_flag = 0;
    pkt.slot_idx = NET_SENTINEL_NONE;
    if (slot_idx >= 0 && slot_idx <= NET_PARTY_MAX_SLOTS - 1) {
        pkt.pos_x = pos_vec[0];
        pkt.pos_z = pos_vec[2];
        pkt.warp_val = warp_val;
        pkt.slot_idx = slot_idx;
        pkt.warp_flag = warp_flag;
        NetSession_SendPacket(&pkt);
    }
}
