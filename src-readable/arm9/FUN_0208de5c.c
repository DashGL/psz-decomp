// FUN_0208de5c - readable. matched: src/arm9/FUN_0208de5c.c
/* Build and send a player turn/position packet (command 29) for valid party slots 0..3. */
#include <psz_net.h>

void NetSync_SendPlayerTurn(void *unused_ctx, s32 slot_idx, s32 *pos_vec, s32 turn_val)
{
    NetPlayerTurnPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_PLAYER_TURN, sizeof(pkt));
    pkt.pos_x = 0;
    pkt.pos_z = 0;
    pkt.slot_idx = NET_SENTINEL_NONE;
    pkt.reserved = 0;
    pkt.turn_val = 0;
    if (slot_idx >= 0 && slot_idx <= NET_PARTY_MAX_SLOTS - 1) {
        pkt.pos_x = pos_vec[0];
        pkt.pos_z = pos_vec[2];
        pkt.slot_idx = slot_idx;
        pkt.turn_val = turn_val;
        NetSession_SendPacket(&pkt);
    }
}
